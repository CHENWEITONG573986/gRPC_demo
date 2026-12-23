# 第 6 章：元数据 / 截止时间 / 取消

本章学习 gRPC 中三个常用的调用控制能力：

- **元数据（Metadata）**：随调用传递的自定义键值对（类似 HTTP 头）；
- **截止时间（Deadline）**：给调用设置超时，防止无限等待；
- **取消（Cancellation）**：客户端主动终止进行中的调用。

> 作者：陈维桐 <qinkili@126.com>

## 工程结构

```
chapter06-metadata-deadline/
├── README.md
├── CMakeLists.txt
├── regen.sh
├── proto/echo.proto
├── generated/
├── server/echo_server.cc
├── client/echo_client.cc
└── docs/
    ├── 6.1-元数据.md
    ├── 6.2-截止时间与超时.md
    └── 6.3-取消.md
```

## 快速运行

```bash
cd chapter06-metadata-deadline
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/echo_server &
./build/echo_client
```

## 分节学习

| 小节 | 主题 |
|------|------|
| [6.1](docs/6.1-元数据.md) | 元数据：AddMetadata / client_metadata / trailing |
| [6.2](docs/6.2-截止时间与超时.md) | deadline 的设置、传播与超时语义 |
| [6.3](docs/6.3-取消.md) | TryCancel 与服务端 IsCancelled |

## 学习目标

1. 会用元数据在客户端与服务端之间传递自定义信息。
2. 理解 deadline 的传播机制，能给调用设置超时。
3. 掌握取消调用的方法，以及服务端如何响应取消。

> 官方参考：https://grpc.io/docs/guides/metadata/ 、 https://grpc.io/docs/guides/deadlines/
