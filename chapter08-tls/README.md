# 第 8 章：TLS 安全通信

gRPC 默认使用明文（insecure）通信，生产环境必须启用 TLS 加密。本章演示如何为 gRPC C++
服务配置 TLS（单向认证）。

> 作者：陈维桐 <qinkili@126.com>

## 工程结构

```
chapter08-tls/
├── README.md
├── CMakeLists.txt
├── regen.sh
├── proto/helloworld.proto
├── generated/
├── certs/                        # 自签名证书（仅教学用）
│   ├── gen_certs.sh              # 重新生成证书的脚本
│   ├── ca.crt / ca.key           # CA 根证书与私钥
│   └── server.crt / server.key   # 服务端证书与私钥
├── server/greeter_server.cc      # SslServerCredentials
├── client/greeter_client.cc      # SslCredentials
└── docs/
    ├── 8.1-TLS基础与证书.md
    └── 8.2-服务端与客户端配置.md
```

## 快速运行

```bash
cd chapter08-tls
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

./build/greeter_server &      # 启动 TLS 服务端
./build/greeter_client 陈维桐  # 客户端经 TLS 连接
```

## 分节学习

| 小节 | 主题 |
|------|------|
| [8.1](docs/8.1-TLS基础与证书.md) | TLS 握手、证书链、SAN |
| [8.2](docs/8.2-服务端与客户端配置.md) | SslServerCredentials / SslCredentials |

## 学习目标

1. 理解 gRPC 的 TLS 认证模型（单向 / 双向）。
2. 能生成自签名证书并正确配置 SAN。
3. 掌握服务端与客户端的 TLS 凭据配置。

> ⚠️ 本目录的证书是**自签名测试证书，仅用于教学**，切勿用于生产环境。

> 官方参考：https://grpc.io/docs/guides/auth/
