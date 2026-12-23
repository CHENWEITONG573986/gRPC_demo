# 第 7 章：拦截器（Interceptor）

拦截器是 gRPC 的"中间件"机制：在 RPC 调用的**关键节点**插入自定义逻辑，且不侵入业务代码。
常用于日志、鉴权、指标统计、链路追踪等横切关注点。

> 作者：陈维桐 <qinkili@126.com>

## 工程结构

```
chapter07-interceptors/
├── README.md
├── CMakeLists.txt
├── regen.sh
├── proto/helloworld.proto
├── generated/
├── server/greeter_server.cc     # 含服务端日志拦截器
├── client/greeter_client.cc     # 含客户端日志拦截器
└── docs/
    ├── 7.1-拦截器概念.md
    ├── 7.2-服务端拦截器.md
    └── 7.3-客户端拦截器.md
```

## 快速运行

```bash
cd chapter07-interceptors
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/greeter_server &
./build/greeter_client 陈维桐
```

输出（注意拦截器日志）：

```
[client-interceptor] 发起调用: /helloworld.Greeter/SayHello
[client] 收到回复: Hello 陈维桐
[server-interceptor] 收到调用: /helloworld.Greeter/SayHello
[server-interceptor] 检测到客户端拦截器注入的元数据
```

## 分节学习

| 小节 | 主题 |
|------|------|
| [7.1](docs/7.1-拦截器概念.md) | 拦截器是什么、钩子点 |
| [7.2](docs/7.2-服务端拦截器.md) | ServerInterceptorFactoryInterface |
| [7.3](docs/7.3-客户端拦截器.md) | ClientInterceptorFactoryInterface |

## 学习目标

1. 理解拦截器的定位与常见用途。
2. 掌握服务端、客户端拦截器的注册方式。
3. 了解钩子点（Hook Point）与 `Proceed` 的含义。

> 官方参考：https://grpc.io/blog/grpc-cpp-interceptors/
