# 第 10 章：综合实战项目（书店服务）

本章用一个完整的「书店」服务，把前面学到的知识串起来，是全书的总复习。

> 作者：陈维桐 <qinkili@126.com>

## 项目覆盖的知识点

| 知识点 | 出处 | 在项目中的体现 |
|--------|------|----------------|
| 一元 RPC | 第 2、4 章 | `GetBook` / `CreateBook` / `DeleteBook` |
| 服务端流式 | 第 4 章 | `ListBooks` |
| 客户端流式 | 第 4 章 | `BatchCreateBooks` |
| 元数据认证 | 第 6 章 | 客户端携带 `authorization` 令牌 |
| 错误处理 | 第 5 章 | NOT_FOUND / ALREADY_EXISTS / INVALID_ARGUMENT / UNAUTHENTICATED |
| 并发安全 | 第 5 章 | 服务端用 `std::mutex` 保护共享数据 |

## 工程结构

```
chapter10-project/
├── README.md
├── CMakeLists.txt
├── regen.sh
├── proto/bookstore.proto
├── generated/
├── server/bookstore_server.cc
├── client/bookstore_client.cc
└── docs/
    ├── 10.1-项目需求与设计.md
    └── 10.2-实现要点.md
```

## 快速运行

```bash
cd chapter10-project
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bookstore_server &
./build/bookstore_client
```

## 分节学习

| 小节 | 主题 |
|------|------|
| [10.1](docs/10.1-项目需求与设计.md) | 需求分析、接口设计、数据模型 |
| [10.2](docs/10.2-实现要点.md) | 服务端/客户端实现要点、扩展方向 |

## 学习目标

1. 能把学过的 gRPC 知识综合运用到一个小型项目中。
2. 掌握服务端并发安全、认证、错误处理的完整套路。
3. 了解真实项目的接口设计思路。

## 扩展练习建议

- 给服务端加上拦截器统一鉴权（复用第 7 章）；
- 启用 TLS（复用第 8 章）；
- 用异步 API 重写服务端（复用第 9 章）；
- 增加双向流式的"实时库存更新"接口（复用第 4 章）。

> 至此，第 0~10 章全部完成，恭喜你学完了 gRPC C++ 的核心内容！🎉
