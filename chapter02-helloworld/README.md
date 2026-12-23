# 第 2 章：Hello World —— 第一个 gRPC 服务

本章带你完成一个最小但完整的 gRPC 应用：定义服务 → 生成代码 → 实现服务端 → 实现客户端 →
编译运行。这是后续所有章节的模板与基础。

> 作者：陈维桐 <qinkili@126.com>

## 工程结构

```
chapter02-helloworld/
├── README.md               # 本文件
├── CMakeLists.txt          # 构建配置
├── regen.sh                # 重新生成 proto 代码
├── proto/
│   └── helloworld.proto    # 服务与消息定义
├── generated/              # 已生成的 C++ 代码（已提交）
│   ├── helloworld.pb.h/.cc
│   └── helloworld.grpc.pb.h/.cc
├── server/
│   └── greeter_server.cc   # 服务端实现
├── client/
│   └── greeter_client.cc   # 客户端实现
└── docs/                   # 分节讲解文档
    ├── 2.1-定义服务.md
    ├── 2.2-生成代码.md
    ├── 2.3-实现服务端.md
    ├── 2.4-实现客户端.md
    └── 2.5-编译运行调试.md
```

## 快速运行

```bash
cd chapter02-helloworld

# 编译
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 先启动服务端
./build/greeter_server &

# 再运行客户端
./build/greeter_client            # 输出: Hello world
./build/greeter_client 陈维桐      # 输出: Hello 陈维桐
```

## 分节学习

| 小节 | 主题 | 对应代码 |
|------|------|----------|
| [2.1](docs/2.1-定义服务.md) | 用 proto 定义 service 与 message | `proto/helloworld.proto` |
| [2.2](docs/2.2-生成代码.md) | 生成并解读 C++ 代码 | `generated/` |
| [2.3](docs/2.3-实现服务端.md) | ServerBuilder + 继承 Service | `server/greeter_server.cc` |
| [2.4](docs/2.4-实现客户端.md) | Channel + Stub 发起调用 | `client/greeter_client.cc` |
| [2.5](docs/2.5-编译运行调试.md) | CMake 构建、运行与调试 | `CMakeLists.txt` |

## 学习目标

1. 掌握 gRPC 开发的**标准四步流程**：定义 → 生成 → 实现 → 运行。
2. 理解服务端三要素：`ServerBuilder`、`RegisterService`、`Server::Wait`。
3. 理解客户端三要素：`Channel`、`Stub`、`ClientContext`。
4. 能独立从零搭建一个可运行的 gRPC 服务。

> 官方教程对照：https://grpc.io/docs/languages/cpp/quickstart/
