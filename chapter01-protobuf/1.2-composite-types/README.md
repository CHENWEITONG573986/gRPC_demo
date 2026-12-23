# 1.2 复合类型

本节介绍 proto3 中组织复杂数据的语法：`repeated`、`enum`、嵌套 message、`oneof`、`map`、
`import` 与保留字段。

> 作者：陈维桐 <qinkili@126.com>

## 1. repeated（数组 / 列表）

在字段类型前加 `repeated` 表示该字段是**零个或多个**元素的集合。

```proto
message Order {
  repeated string item_names = 1;      // 字符串列表
  repeated int32  quantities = 2;      // 整数列表
}
```

C++ 中映射为 `google::protobuf::RepeatedField<T>`（标量）或 `RepeatedPtrField<T>`（message/string），
用法类似 `std::vector`：

```cpp
order.add_item_names("apple");   // 追加元素
int n = order.item_names_size(); // 元素个数
```

## 2. enum（枚举）

```proto
enum PhoneType {
  PHONE_TYPE_UNSPECIFIED = 0;  // proto3 要求第一个枚举值必须为 0
  PHONE_TYPE_MOBILE = 1;
  PHONE_TYPE_HOME = 2;
}

message Phone {
  string number = 1;
  PhoneType type = 2;
}
```

> 注意：proto3 枚举值必须是**全大写 + 下划线**，且**第一个值必须为 0**。

## 3. 嵌套 message

message 可以嵌套定义，形成层级结构：

```proto
message Person {
  string name = 1;

  message Address {          // 嵌套消息
    string city = 1;
    string street = 2;
  }
  Address address = 2;       // 使用嵌套消息作为字段类型
}
```

C++ 中嵌套消息的类型名为 `Person_Address`。

## 4. oneof（多选一）

`oneof` 表示其中**最多只有一个字段**会被设置。设置其中一个字段会自动清空其他字段。

```proto
message Contact {
  oneof contact_method {      // 二选一
    string email = 1;
    string phone = 2;
  }
}
```

典型场景：一个值可能是多种类型之一（如"可能是邮箱也可能是手机号"）。

## 5. map（映射表）

```proto
message Student {
  map<string, int32> scores = 1;   // 科目 -> 分数
  map<int32, string> id_to_name = 2;
}
```

限制：key 不能是 `float`/`double`/`bytes`；map 不能是 `repeated`。

C++ 中映射为 `google::protobuf::Map<std::string, int32>`，用法类似 `std::map`。

## 6. import（复用与拆分）

大型项目会把消息定义拆分到多个文件，通过 `import` 复用：

```proto
// address.proto
syntax = "proto3";
package common;
message Address { string city = 1; }

// person.proto
syntax = "proto3";
package tutorial;
import "common/address.proto";   // 导入

message Person {
  string name = 1;
  common.Address address = 2;    // 用包名 + 消息名引用
}
```

## 7. reserved（保留字段，防误用）

当字段被废弃后，为避免后人复用编号导致兼容性问题，用 `reserved` 声明保留：

```proto
message Foo {
  reserved 2, 15, 9 to 11;              // 保留编号
  reserved "old_field", "legacy";       // 保留字段名
}
```

> 字段名与编号**不能同时**出现在同一条 reserved 语句中。

## 8. 完整示例

见本目录下的 [person.proto](./person.proto)，它综合运用了本节全部语法。

## 9. 小结

- `repeated` 表示列表，`enum` 定义枚举，`oneof` 表示多选一，`map` 表示映射。
- `import` 用于跨文件复用，`reserved` 防止字段编号被误用。
- 这些语法是后续定义 gRPC 服务消息的基础。

> 作者：陈维桐 <qinkili@126.com>
