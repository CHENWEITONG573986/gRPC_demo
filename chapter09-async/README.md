# 第 9 章：异步 API（CompletionQueue）

前几章用的都是**同步 API**（调用阻塞直到返回）。本章学习 **异步 API**：调用立即返回，结果通过
**CompletionQueue（完成队列）** 异步通知，用单个事件循环即可处理海量并发请求。

> 作者：陈维桐 <qinkili@126.com>

## 工程结构

```
chapter09-async/
├── README.md
├── CMakeLists.txt
├── regen.sh
├── proto/helloworld.proto
├── generated/
├── server/async_server.cc     # 异步服务端（CallData 状态机）
├── client/async_client.cc     # 异步客户端
└── docs/
    ├── 9.1-异步模型概述.md
    ├── 9.2-异步服务端.md
    └── 9.3-异步客户端.md
```

## 快速运行

```bash
cd chapter09-async
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/async_server &
./build/async_client
```

## 分节学习

| 小节 | 主题 |
|------|------|
| [9.1](docs/9.1-异步模型概述.md) | 同步 vs 异步、CompletionQueue 模型 |
| [9.2](docs/9.2-异步服务端.md) | CallData 状态机 + 事件循环 |
| [9.3](docs/9.3-异步客户端.md) | AsyncSayHello + Finish + Next |

## 学习目标

1. 理解 CompletionQueue 的事件驱动模型。
2. 掌握异步服务端的状态机写法。
3. 掌握异步客户端的调用方式。

> 官方参考：https://grpc.io/docs/languages/cpp/async/
