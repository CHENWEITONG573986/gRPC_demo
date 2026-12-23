# gRPC C++ 教学仓库

一个分章节、循序渐进的 **gRPC (C++)** 学习仓库。每个章节包含详细的 Markdown 教学文档与
可编译、可运行的示例代码，代码遵循 **Google 开源 C++ 代码风格** 并使用 **Doxygen 风格注释**。

- 语言：C++17
- 构建系统：CMake
- gRPC 版本：1.85.x（protobuf 35.x）
- 代码风格：Google C++ Style + clang-format
- 文档注释：Doxygen（`@brief` / `@param` / `@return` / `@author`）

> 作者：陈维桐 <qinkili@126.com>

---

## 目录结构

```
gRPC_demo/
├── README.md                      # 本文件（总览 + 快速开始）
├── .clang-format                  # Google 风格格式化配置
├── .vscode/                       # VS Code 配置（includePath 已补全，杜绝 include 报错）
│   ├── c_cpp_properties.json
│   ├── settings.json
│   └── extensions.json
├── docs/
│   └── 00-环境准备.md              # 环境准备（工具链安装与配置）
├── chapter00-introduction/        # 第 0 章：gRPC 概述（概念为主）
├── chapter01-protobuf/            # 第 1 章：Protocol Buffers 基础
├── chapter02-helloworld/          # 第 2 章：第一个 gRPC 服务（Hello World）
├── chapter03-core-concepts/       # 第 3 章：gRPC 核心概念
├── chapter04-rpc-patterns/        # 第 4 章：四种 RPC 通信模式
├── chapter05-errors/              # 第 5 章：错误处理与状态码
├── chapter06-metadata-deadline/   # 第 6 章：元数据 / 截止时间 / 取消
├── chapter07-interceptors/        # 第 7 章：拦截器
├── chapter08-tls/                 # 第 8 章：TLS 安全通信
├── chapter09-async/               # 第 9 章：异步 API（CompletionQueue）
└── chapter10-project/             # 第 10 章：综合实战项目（书店）
```

## 章节规划

| 章节 | 主题 | 内容 |
|------|------|------|
| 第 0 章 | gRPC 概述 | RPC 概念、gRPC 架构、与 REST 对比 |
| 第 1 章 | Protocol Buffers | proto3 语法、复合类型、代码生成、序列化 |
| 第 2 章 | Hello World | 首个 service、服务端、客户端、编译运行 |
| 第 3 章 | 核心概念 | Channel / Stub / Context / 同步 vs 异步 |
| 第 4 章 | 四种 RPC 模式 | Unary、服务端流、客户端流、双向流 |
| 第 5 章 | 错误处理 | Status 与状态码 |
| 第 6 章 | 元数据 / 截止时间 / 取消 | Metadata、Deadline、Cancellation |
| 第 7 章 | 拦截器 | Interceptor（服务端/客户端） |
| 第 8 章 | TLS 安全通信 | 证书生成、SslCredentials |
| 第 9 章 | 异步 API | CompletionQueue 事件驱动模型 |
| 第 10 章 | 综合实战项目 | 书店服务（综合运用） |

## 快速开始

### 1. 环境要求

- Linux（Ubuntu 等）
- CMake >= 3.16
- g++ >= 11（支持 C++17）
- gRPC + protobuf 开发库（含 `protoc` 与 `grpc_cpp_plugin`）

> 详细安装步骤见 [docs/00-环境准备.md](docs/00-环境准备.md)。

### 2. 构建与运行某个章节

每个章节都是一个**独立可构建**的 CMake 工程。以第 2 章为例：

```bash
# 进入章节目录
cd chapter02-helloworld

# 配置 + 编译
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 运行（先启动服务端，再运行客户端）
./build/greeter_server &
./build/greeter_client
```

### 3. 一键构建所有章节

```bash
./scripts/build_all.sh
```

## VS Code 配置说明

- 打开仓库根目录（`gRPC_demo/`）作为工作区。
- 已内置 `.vscode/c_cpp_properties.json`，`includePath` 覆盖：
  - `${workspaceFolder}/**`（所有章节源码与生成代码）
  - `${env:HOME}/miniconda3/include`（gRPC / protobuf 头文件）
- 若执行过 CMake 构建，还会自动读取 `build/compile_commands.json`，IntelliSense 最精确。
- **杜绝 include 报错**：由于各章节的 `*.pb.h` / `*.grpc.pb.h` 已生成并提交到
  `generated/` 目录，打开源码即可直接跳转，无需先编译。

## 参考官方资料

- gRPC 官方文档：https://grpc.io/docs/
- gRPC C++ 教程：https://grpc.io/docs/languages/cpp/
- Protocol Buffers 官方：https://protobuf.dev/
- gRPC 源码仓库：https://github.com/grpc/grpc

## License

教学用途，代码可自由参考使用。
