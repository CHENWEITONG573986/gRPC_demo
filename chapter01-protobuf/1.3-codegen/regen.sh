#!/usr/bin/env bash
#
# 演示如何用 protoc 从 .proto 生成 C++ 消息代码。
#
# 本脚本把 ../1.1-syntax-basics/basic.proto 编译到本目录 generated/ 下，
# 用于直观观察生成产物。完整（含 gRPC service）的生成流程见第 2 章。
#
# @author 陈维桐 <qinkili@126.com>
#
set -euo pipefail

# protoc 路径（miniconda 安装）
PROTOC="${PROTOC:-$HOME/miniconda3/bin/protoc}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="${SCRIPT_DIR}/generated"

mkdir -p "${OUT_DIR}"

# 生成消息代码（basic.proto 不含 service，只需 --cpp_out）
"${PROTOC}" \
  -I "${SCRIPT_DIR}/../1.1-syntax-basics" \
  --cpp_out="${OUT_DIR}" \
  basic.proto

echo "✅ 已生成到: ${OUT_DIR}"
ls -la "${OUT_DIR}"
