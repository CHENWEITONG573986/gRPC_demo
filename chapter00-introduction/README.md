# 第 0 章：gRPC 概述

本章从宏观角度介绍 gRPC 与 RPC 的基本概念，帮助你建立整体认知，为后续章节的代码实践打下基础。
本章以概念讲解为主，不涉及代码。

> 作者：陈维桐 <qinkili@126.com>

---

## 目录

- [0.1 什么是 RPC](./0.1-什么是RPC.md)
- [0.2 gRPC 架构与工作原理](./0.2-gRPC架构与工作原理.md)
- [0.3 gRPC 与其他方案对比](./0.3-gRPC与其他方案对比.md)

## 学习目标

学完本章，你应该能够：

1. 解释 RPC（远程过程调用）的核心思想，以及它与本地函数调用的区别。
2. 描述 gRPC 的整体架构：Proto 定义 → 代码生成 → Stub 调用 → 序列化传输。
3. 理解 gRPC 与 REST / HTTP、Thrift 等方案的差异与适用场景。
4. 明确后续章节的学习路线。

## 前置阅读

在进入代码之前，建议先浏览官方文档：

- [gRPC 官方文档 - 什么是 gRPC](https://grpc.io/docs/what-is-grpc/)
- [gRPC 官方文档 - 核心概念](https://grpc.io/docs/what-is-grpc/core-concepts/)
