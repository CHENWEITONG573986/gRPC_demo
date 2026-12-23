# 第 1 章：Protocol Buffers 基础

Protocol Buffers（简称 protobuf）是 gRPC 的**语言基础**与**序列化机制**。在写任何 gRPC 服务前，
必须先掌握 protobuf。

本章按 4 节递进：

| 小节 | 主题 | 说明 |
|------|------|------|
| 1.1 | proto3 语法基础 | 标量类型、message、字段编号、默认值 |
| 1.2 | 复合类型 | repeated、enum、嵌套、oneof、map、import |
| 1.3 | protoc 代码生成 | 编译 proto、grpc_cpp_plugin、产物解读 |
| 1.4 | 序列化 / 反序列化 | 用 C++ API 读写 protobuf 消息（可编译运行） |

> 作者：陈维桐 <qinkili@126.com>

## 学习目标

1. 能独立编写 proto3 文件，正确使用标量类型、字段编号与复合类型。
2. 理解 protobuf 的序列化结果为何比 JSON 更小更快。
3. 能使用 `protoc` 生成 C++ 代码并解读产物。
4. 能用 C++ API 完成消息的序列化与反序列化。

## 官方参考

- [Protocol Buffers 语言指南 (proto3)](https://protobuf.dev/programming-guides/proto3/)
- [Protobuf C++ 教程](https://protobuf.dev/getting-started/cpptutorial/)
