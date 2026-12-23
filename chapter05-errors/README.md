# 第 5 章：错误处理与状态码

gRPC 用统一的 **Status（状态）** 模型表示调用结果，它比"返回码 + 异常"更规范。本章学习如何
返回错误、识别错误、优雅处理错误。

> 作者：陈维桐 <qinkili@126.com>

## 工程结构

```
chapter05-errors/
├── README.md
├── CMakeLists.txt
├── regen.sh
├── proto/error_demo.proto          # 会返回各种错误的服务定义
├── generated/
├── server/error_demo_server.cc     # 服务端：返回不同状态码
├── client/error_demo_client.cc     # 客户端：识别并处理错误
└── docs/
    ├── 5.1-Status与状态码.md
    └── 5.2-错误处理最佳实践.md
```

## 快速运行

```bash
cd chapter05-errors
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

./build/error_demo_server &     # 先启动服务端
./build/error_demo_client       # 运行客户端
```

## 演示的错误

| 场景 | 状态码 | 数值 |
|------|--------|------|
| 除数为 0 | `INVALID_ARGUMENT` | 3 |
| 查询不存在的用户 | `NOT_FOUND` | 5 |
| 创建已存在的用户 | `ALREADY_EXISTS` | 6 |
| 创建空名用户 | `INVALID_ARGUMENT` | 3 |

## 分节学习

| 小节 | 主题 |
|------|------|
| [5.1](docs/5.1-Status与状态码.md) | `grpc::Status` 与全部状态码详解 |
| [5.2](docs/5.2-错误处理最佳实践.md) | 何时用哪个码、错误信息规范、客户端处理模式 |

## 学习目标

1. 掌握 `grpc::Status` 的构造与判读（`ok()` / `error_code()` / `error_message()`）。
2. 熟记常用状态码及适用场景。
3. 能在服务端正确返回错误、在客户端优雅处理错误。

> 官方参考：https://grpc.io/docs/guides/status-codes/
