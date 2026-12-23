# 1.4 序列化 / 反序列化

本节用 C++ 代码实际操作 protobuf 消息，掌握最核心的两个能力：**序列化**（把对象编码为字节流）
与**反序列化**（把字节流解码为对象）。这是 gRPC 传输消息的底层机制。

> 作者：陈维桐 <qinkili@126.com>

## 1. 工程结构

```
1.4-serialization/
├── README.md          # 本文件
├── CMakeLists.txt     # 构建配置
├── regen.sh           # 重新生成 protobuf 代码
├── proto/
│   └── person.proto   # 消息定义
├── generated/         # 已生成的 C++ 代码（已提交）
│   ├── person.pb.h
│   └── person.pb.cc
└── src/
    └── main.cc        # 示例代码
```

## 2. 构建与运行

```bash
cd chapter01-protobuf/1.4-serialization

# 配置 + 编译
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 运行
./build/serialization_demo
```

输出示例：

```
===== 序列化结果 =====
protobuf 二进制大小 : 103 字节
JSON 文本大小       : 205 字节
===== 反序列化结果 =====
name    = Alice
age     = 30
...
```

> 同一个消息，protobuf 二进制比 JSON 文本小约一半，且解析更快——这正是 gRPC 高性能的原因之一。

## 3. 核心 API

### 3.1 序列化

```cpp
std::string binary;
person.SerializeToString(&binary);   // 序列化到 std::string
// 另有 SerializeToArray / SerializeToOstream 等变体
```

### 3.2 反序列化

```cpp
demo::Person person;
person.ParseFromString(binary);      // 从 std::string 反序列化
// 另有 ParseFromArray / ParseFromIstream 等变体
```

### 3.3 字段访问

| 字段类型 | 写 | 读 |
|----------|-----|-----|
| 标量 `int32` / `string` | `set_age(30)` | `age()` |
| 枚举 | `set_gender(...)` | `gender()` |
| 嵌套消息 | `mutable_address()` 返回指针 | `address()` 返回引用 |
| `repeated` | `add_hobbies("x")` | `hobbies(i)` / 遍历 |
| `map` | `(*mutable_scores())["k"]=v` | `scores().at("k")` |
| `oneof` | `set_email(...)` | `has_email()` / `email()` |

## 4. 一个易混淆点：protobuf 对象的比较

protobuf 消息对象重载了 `==`，比较的是**字段值**，而不是内存地址：

```cpp
demo::Person a, b;
a.set_name("x"); b.set_name("x");
assert(a == b);          // true，按值比较
assert(&a != &b);        // 但它们是不同对象
```

## 5. 小结

- `SerializeToString` / `ParseFromString` 是 protobuf 消息与字节流互转的入口。
- 各类字段有不同的读写方法，记忆方法见上表。
- protobuf 二进制比 JSON 更小更快，是 gRPC 的序列化基础。

> 下一章：把 `service` 加进来，正式进入 gRPC 的世界。

> 作者：陈维桐 <qinkili@126.com>
