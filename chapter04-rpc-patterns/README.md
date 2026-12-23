# 第 4 章：四种 RPC 通信模式

gRPC 支持四种 RPC 模式，本章用一个"计算器"服务逐一演示。这是 gRPC 最核心、最常用的能力，
尤其流式调用是 gRPC 相对 REST 的重要优势。

> 作者：陈维桐 <qinkili@126.com>

## 四种模式一览

| 模式 | proto 写法 | 适用场景 |
|------|-----------|----------|
| ① 一元 RPC | `rpc F(A) returns (B)` | 普通请求-响应 |
| ② 服务端流式 | `rpc F(A) returns (stream B)` | 服务端推送、大文件下载 |
| ③ 客户端流式 | `rpc F(stream A) returns (B)` | 批量上传、聚合计算 |
| ④ 双向流式 | `rpc F(stream A) returns (stream B)` | 实时聊天、双向交互 |

## 工程结构

```
chapter04-rpc-patterns/
├── README.md
├── CMakeLists.txt
├── regen.sh
├── proto/calculator.proto          # 4 个 RPC 定义
├── generated/
├── server/calculator_server.cc     # 4 个 RPC 的服务端实现
├── client/calculator_client.cc     # 4 个 RPC 的客户端调用
└── docs/
    ├── 4.1-一元RPC.md
    ├── 4.2-服务端流式.md
    ├── 4.3-客户端流式.md
    └── 4.4-双向流式.md
```

## 快速运行

```bash
cd chapter04-rpc-patterns
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 终端 1
./build/calculator_server
# 终端 2
./build/calculator_client
```

## 分节学习

| 小节 | 模式 | 关键 API |
|------|------|----------|
| [4.1](docs/4.1-一元RPC.md) | 一元 | 与第 2 章相同 |
| [4.2](docs/4.2-服务端流式.md) | 服务端流 | `ServerWriter` / `ClientReader` |
| [4.3](docs/4.3-客户端流式.md) | 客户端流 | `ServerReader` / `ClientWriter` |
| [4.4](docs/4.4-双向流式.md) | 双向流 | `ServerReaderWriter` / `ClientReaderWriter` |

## 学习目标

1. 能读懂带 `stream` 关键字的 proto 定义。
2. 掌握四种模式在服务端/客户端的标准写法。
3. 理解流式 API 的 `Write` / `Read` / `WritesDone` / `Finish` 语义。

> 官方参考：https://grpc.io/docs/what-is-grpc/core-concepts/#rpc-life-cycle
