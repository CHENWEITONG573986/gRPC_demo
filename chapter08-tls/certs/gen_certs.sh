#!/usr/bin/env bash
#
# 生成演示用的自签名证书（仅用于教学，切勿用于生产环境）。
#
# 产物:
#   ca.crt      CA 根证书（客户端用它校验服务端）
#   ca.key      CA 私钥
#   server.crt  服务端证书（由 CA 签发，含 localhost 的 SAN）
#   server.key  服务端私钥
#
# @author 陈维桐 <qinkili@126.com>
#
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

echo "==> 1. 生成 CA 根证书"
openssl req -x509 -newkey rsa:2048 -days 3650 -nodes \
  -keyout ca.key -out ca.crt \
  -subj "/CN=gRPC-Demo-CA"

echo "==> 2. 生成服务端私钥与证书签名请求(CSR)"
openssl req -newkey rsa:2048 -nodes \
  -keyout server.key -out server.csr \
  -subj "/CN=localhost"

echo "==> 3. 用 CA 签发服务端证书（附加 localhost 的 SAN）"
cat > san.cnf <<'EOF'
subjectAltName = DNS:localhost, IP:127.0.0.1
EOF
openssl x509 -req -in server.csr -CA ca.crt -CAkey ca.key -CAcreateserial \
  -out server.crt -days 3650 -extfile san.cnf

echo "==> 清理临时文件"
rm -f server.csr san.cnf ca.srl

echo "✅ 证书生成完成:"
ls -la ca.crt ca.key server.crt server.key
