/**
 * @file echo_server.cc
 * @brief 第 6 章：元数据 / 截止时间 / 取消的服务端实现。
 *
 * 演示：
 *   1. UnaryEcho：读取客户端元数据，并通过尾部元数据（trailing metadata）返回服务端信息；
 *   2. SlowEcho：模拟耗时操作，期间周期性检查是否被取消（IsCancelled）。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

#include <grpcpp/grpcpp.h>

#include "echo.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using echo::Echo;
using echo::EchoReply;
using echo::EchoRequest;

namespace {

/**
 * @brief Echo 服务实现。
 */
class EchoServiceImpl final : public Echo::Service {
 public:
  /**
   * @brief 一元回显：演示元数据的读取与返回。
   *
   * @param context 服务端上下文，可读取客户端元数据、写入尾部元数据。
   * @param request 请求。
   * @param reply   响应。
   * @return Status::OK。
   */
  Status UnaryEcho(ServerContext* context, const EchoRequest* request,
                   EchoReply* reply) override {
    // ---- 读取客户端元数据 ----
    // client_metadata() 返回客户端通过 ClientContext::AddMetadata 发送的键值对。
    const auto& client_md = context->client_metadata();

    // string_ref 需要用 data()/size() 构造 std::string。
    std::string client_name = "unknown";
    auto it = client_md.find("client-name");
    if (it != client_md.end()) {
      client_name.assign(it->second.data(), it->second.size());
    }
    std::cout << "[server] 收到客户端元数据 client-name = " << client_name
              << std::endl;

    // ---- 设置尾部元数据 ----
    // 尾部元数据在响应发送完之后才会返回给客户端，适合放服务端信息、统计等。
    context->AddTrailingMetadata("server-version", "1.0");
    context->AddTrailingMetadata("server-name", "echo-server");

    reply->set_message("echo: " + request->message());
    return Status::OK;
  }

  /**
   * @brief 慢速回显：模拟耗时操作，周期性检查取消状态。
   *
   * @param context 服务端上下文。
   * @param request 请求。
   * @param reply   响应。
   * @return Status::OK，或 CANCELLED（被取消）。
   */
  Status SlowEcho(ServerContext* context, const EchoRequest* request,
                  EchoReply* reply) override {
    // 模拟耗时约 10 秒的工作，每 100ms 检查一次取消状态。
    for (int i = 0; i < 100; ++i) {
      // 客户端取消或截止时间到期都会使 IsCancelled 返回 true。
      if (context->IsCancelled()) {
        std::cout << "[server] SlowEcho 被取消" << std::endl;
        return Status(grpc::StatusCode::CANCELLED, "调用被取消");
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    reply->set_message("slow echo done: " + request->message());
    return Status::OK;
  }
};

}  // namespace

/**
 * @brief 程序入口。
 */
int main() {
  EchoServiceImpl service;
  ServerBuilder builder;
  builder.AddListeningPort("0.0.0.0:50051", grpc::InsecureServerCredentials());
  builder.RegisterService(&service);
  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] 监听 0.0.0.0:50051" << std::endl;
  server->Wait();
  return 0;
}
