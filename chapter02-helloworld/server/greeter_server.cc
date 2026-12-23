/**
 * @file greeter_server.cc
 * @brief 第 2 章：gRPC 服务端实现（Hello World）。
 *
 * 演示使用 gRPC C++ 同步 API 搭建一个最小服务端：
 *   1. 继承生成的 Greeter::Service 基类，重写 SayHello 实现业务逻辑；
 *   2. 用 ServerBuilder 配置监听地址、注册服务；
 *   3. BuildAndStart 启动服务，Wait 阻塞直到进程被终止。
 *
 * 运行方式（先启动服务端，再另开终端运行客户端）：
 *   ./build/greeter_server
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "helloworld.grpc.pb.h"

// 引入 gRPC 与业务消息相关的命名空间，简化书写。
using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

namespace {

/**
 * @brief Greeter 服务的具体实现。
 *
 * 继承 protoc 生成的 `Greeter::Service` 抽象基类，重写虚函数即可。
 * 每个 RPC 方法对应一个虚函数，框架会在收到请求时调用它。
 */
class GreeterServiceImpl final : public Greeter::Service {
 public:
  /**
   * @brief 实现 SayHello 一元 RPC。
   *
   * @param context 服务端上下文，携带元数据、截止时间等请求信息。
   * @param request 客户端发来的请求消息（含 name 字段）。
   * @param reply   用于回填的响应消息，写入 message 字段。
   * @return grpc::Status 调用结果，OK 表示成功。
   */
  Status SayHello(ServerContext* context, const HelloRequest* request,
                  HelloReply* reply) override {
    // 本示例不读取 context，为避免"未使用参数"告警，显式忽略。
    (void)context;

    // 读取请求中的姓名，拼出问候语写回响应。
    std::string prefix("Hello ");
    reply->set_message(prefix + request->name());

    // 打印服务端日志，便于观察调用过程。
    std::cout << "[server] SayHello called, name = " << request->name()
              << std::endl;

    // 返回 OK 状态，表示本次调用成功。
    return Status::OK;
  }
};

/**
 * @brief 启动 gRPC 服务端。
 *
 * @param listen_address 监听地址，形如 "0.0.0.0:50051"。
 */
void RunServer(const std::string& listen_address) {
  GreeterServiceImpl service;  ///< 业务服务实现对象

  ServerBuilder builder;  ///< 服务端构建器，负责配置与创建 Server

  // ① 添加监听地址，并指定使用"不安全"的明文凭据（无 TLS）。
  //    生产环境应改用 TlsServerCredentials（见后续 TLS 章节）。
  builder.AddListeningPort(listen_address, grpc::InsecureServerCredentials());

  // ② 注册服务实现。
  builder.RegisterService(&service);

  // ③ 构建并启动服务端。BuildAndStart 返回一个阻塞式 Server。
  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] 监听地址: " << listen_address << std::endl;

  // ④ 阻塞当前线程，直到服务端被外部终止（Ctrl+C）。
  //    服务端实际在内部的线程池中处理请求。
  server->Wait();
}

}  // namespace

/**
 * @brief 程序入口。
 *
 * @return 0 表示正常退出。
 */
int main() {
  // 监听所有网卡的 50051 端口。
  const std::string listen_address = "0.0.0.0:50051";
  RunServer(listen_address);
  return 0;
}
