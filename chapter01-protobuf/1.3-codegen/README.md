# 1.3 protoc 代码生成

本节讲解如何用 `protoc` 把 `.proto` 文件编译成 C++ 代码，以及生成的产物分别是什么、怎么用。

> 作者：陈维桐 <qinkili@126.com>

## 1. 工具链回顾

| 工具 | 作用 |
|------|------|
| `protoc` | protobuf 官方编译器，负责生成**消息类**（序列化相关） |
| `grpc_cpp_plugin` | gRPC 提供的 protoc 插件，负责生成**服务类与 Stub**（RPC 相关） |

只有消息、没有 service 的 proto，只需 `protoc`；含 `service` 的 proto，还需 `grpc_cpp_plugin`。

## 2. 生成命令

```bash
# ① 生成消息代码（所有 proto 都必须做）
protoc -I <proto目录> --cpp_out=<输出目录> <xxx.proto>

# ② 生成 gRPC 服务代码（仅当 proto 里有 service 定义）
protoc -I <proto目录> \
       --grpc_out=<输出目录> \
       --plugin=protoc-gen-grpc=<grpc_cpp_plugin路径> \
       <xxx.proto>
```

### 参数说明

- `-I` / `--proto_path`：proto 文件搜索路径（import 依赖也在此查找）。
- `--cpp_out`：消息类输出目录。
- `--grpc_out`：gRPC 服务类输出目录。
- `--plugin=protoc-gen-grpc=...`：指定 gRPC 代码生成插件的绝对路径。

### 本机示例

以第 2 章的 `helloworld.proto` 为例（在本仓库根目录执行）：

```bash
PROTOC="$HOME/miniconda3/bin/protoc"
PLUGIN="$HOME/miniconda3/bin/grpc_cpp_plugin"

$PROTOC -I chapter02-helloworld/proto \
        --cpp_out=chapter02-helloworld/generated \
        --grpc_out=chapter02-helloworld/generated \
        --plugin=protoc-gen-grpc=$PLUGIN \
        chapter02-helloworld/proto/helloworld.proto
```

> 各章节均已提供 `regen.sh` 脚本，一键重新生成，见 [本目录 regen.sh](./regen.sh)。

## 3. 生成产物解读

对 `helloworld.proto`（含 `message` 与 `service`）会生成 4 个文件：

| 文件 | 内容 | 作用 |
|------|------|------|
| `helloworld.pb.h` / `.pb.cc` | 消息类 | `HelloRequest`、`HelloReply` 的类定义与序列化实现 |
| `helloworld.grpc.pb.h` / `.grpc.pb.cc` | 服务类 | `Greeter::Service`（服务端基类）、`Greeter::Stub`（客户端桩） |

### 3.1 消息类（.pb.h）

```cpp
// 为每个 message 生成一个 C++ 类，继承 google::protobuf::Message
class HelloRequest final : public ::google::protobuf::Message {
 public:
  // 字段访问器（getter / setter / mutable）
  void set_name(const std::string& value);
  const std::string& name() const;
  std::string* mutable_name();

  // 序列化 / 反序列化
  bool SerializeToString(std::string* output) const;
  bool ParseFromString(const std::string& data);
  // ... 还有 SerializeToArray / ParseFromArray 等
};
```

### 3.2 服务类（.grpc.pb.h）

```cpp
// 服务端基类：你需要继承它并实现 SayHello
class Greeter::Service {
 public:
  virtual ::grpc::Status SayHello(
      ::grpc::ServerContext* context,
      const ::helloworld::HelloRequest* request,
      ::helloworld::HelloReply* response) = 0;
};

// 客户端桩：封装了发起 RPC 的全部细节
class Greeter::Stub {
 public:
  // 同步调用
  ::grpc::Status SayHello(
      ::grpc::ClientContext* context,
      const ::helloworld::HelloRequest& request,
      ::helloworld::HelloReply* response);
  // 异步调用（返回 ClientAsyncResponseReader）
  ::grpc::ClientAsyncResponseReader<...>* AsyncSayHello(...);
};
```

## 4. 生成代码的命名映射

| proto | C++ |
|-------|-----|
| `package tutorial;` | 命名空间 `tutorial` |
| `message Person` | 类 `Person` |
| `Person.Address`（嵌套） | 类 `Person_Address` |
| `enum PhoneType` | 枚举 `PhoneType` |
| 字段 `first_name` | 方法 `first_name()` / `set_first_name()` |

## 5. 小结

- `protoc` 生成**消息类**，`grpc_cpp_plugin` 生成**服务类 + Stub**。
- 生成代码是"服务契约"的 C++ 体现，业务代码围绕它展开。
- 下一节我们先只用手工调用 `protoc` 生成的**消息类**，练习序列化/反序列化。

> 作者：陈维桐 <qinkili@126.com>
