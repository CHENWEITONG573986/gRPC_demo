# 1.1 proto3 语法基础

## 1. 一个最小的 proto 文件

```proto
syntax = "proto3";        // ① 声明使用 proto3 语法（当前主流）
package tutorial;         // ② 包名，避免命名冲突，生成代码时映射为 C++ 命名空间

message Person {          // ③ 定义一个消息（相当于 C++ 的 struct/class）
  string name = 1;        // ④ 字段：类型 + 名称 + 字段编号
  int32  age  = 2;
}
```

要点：

- **`syntax = "proto3"`** 必须是第一行（注释除外）。
- **`package`** 用于组织命名空间，强烈建议写上。
- **`message`** 是核心概念，表示一个可序列化的数据结构。
- **每个字段必须有唯一编号**，这是字段在二进制编码中的"身份证"，不能随意修改。

## 2. 标量类型（Scalar Types）

proto3 支持的基础类型与 C++ 的对应关系：

| proto3 类型 | 说明 | C++ 类型 |
|-------------|------|----------|
| `double` / `float` | 浮点数 | double / float |
| `int32` / `int64` | 有符号整数 | int32_t / int64_t |
| `uint32` / `uint64` | 无符号整数 | uint32_t / uint64_t |
| `sint32` / `sint64` | 有符号整数（负数编码更高效） | int32_t / int64_t |
| `fixed32` / `fixed64` | 定长整数（大数更快） | uint32_t / uint64_t |
| `sfixed32` / `sfixed64` | 定长有符号整数 | int32_t / int64_t |
| `bool` | 布尔 | bool |
| `string` | UTF-8 字符串 | std::string |
| `bytes` | 任意字节序列 | std::string |

> 经验：普通整数用 `int32`/`int64`；若经常出现负数且量大用 `sint32`/`sint64`；
> 若数值很大用 `fixed64`。

## 3. 字段编号（Field Number）

- 范围 **1 ~ 2^29 - 1**（536870911）。
- **19000 ~ 19999** 是保留编号，不可使用（protobuf 内部保留）。
- **1 ~ 15** 只用 1 个字节编码，**16 ~ 2047** 用 2 个字节。因此高频字段尽量用 1~15。
- **编号一旦分配并被使用，就不要再修改或复用**（否则老数据无法兼容解析）。

```proto
message Bad {
  int32 ok = 15;      // ✅ 1 字节
  int32 also_ok = 16; // ✅ 2 字节
  int32 bad = 19000;  // ❌ 保留段，编译报错
}
```

## 4. 默认值（proto3 的重要特性）

proto3 中，**未赋值的字段会取默认值**，且序列化时**默认值字段不会被写入**（节省空间）。
这带来一个坑：无法区分"字段未设置"和"字段被显式设为默认值"。

| 类型 | 默认值 |
|------|--------|
| 数值类型 | 0 |
| `bool` | false |
| `string` | ""（空字符串） |
| `bytes` | 空 |
| `enum` | 第一个枚举值（必须为 0） |
| `message` | 未设置（null） |

## 5. 命名规范（Google 官方推荐）

| 对象 | 规范 | 示例 |
|------|------|------|
| 文件名 | 小写 + 下划线 | `person_info.proto` |
| message 名 | 大驼峰 | `PersonInfo` |
| 字段名 | 小写 + 下划线 | `first_name` |
| service / rpc | 大驼峰 | `SearchService` / `Search` |
| enum 名 | 大驼峰 | `PhoneType` |
| enum 值 | 全大写 + 下划线 | `PHONE_TYPE_MOBILE` |

## 6. 小结

- proto3 文件 = `syntax` + `package` + 若干 `message`。
- 字段 = 类型 + 名称 + **唯一编号**。
- 默认值语义是 proto3 最易踩坑之处。
- 命名要遵循 Google 官方规范。

> 作者：陈维桐 <qinkili@126.com>
