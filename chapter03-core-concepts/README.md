# 第 3 章：gRPC 核心概念

上一章我们跑通了 Hello World，但其中的 `Channel`、`Stub`、`Context` 只是"照猫画虎"地用了，
还没有真正理解。本章深入这些核心对象，理解它们的分工与用法。

> 作者：陈维桐 <qinkili@126.com>

## 分节

| 小节 | 主题 |
|------|------|
| [3.1](docs/3.1-Channel.md) | Channel：连接的抽象 |
| [3.2](docs/3.2-Stub.md) | Stub：调用的入口（同步 vs 阻塞） |
| [3.3](docs/3.3-Context.md) | ServerContext 与 ClientContext |
| [3.4](docs/3.4-同步与异步API.md) | 同步 API 与异步 API 全景 |

## 演示代码

`demo/` 是一个可运行的示例，演示：

- `NewStub` 的同步调用（以及已移除的 `NewBlockingStub` 的历史说明）；
- `Channel` 的连接状态（`GetState` / `WaitForConnected`）；
- 用 `ClientContext` 设置超时。

```bash
cd chapter03-core-concepts/demo
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/demo_server &
./build/demo_client
```

## 学习目标

1. 理解 Channel 是"逻辑连接"，Stub 是"调用入口"。
2. 理解 `NewStub` 如何同时提供同步与异步接口（旧版 `NewBlockingStub` 已移除）。
3. 知道 Context 携带了每次调用的元信息（超时、元数据等）。
4. 建立同步 API 与异步 API 的整体图景。

> 官方参考：https://grpc.io/docs/what-is-grpc/core-concepts/
