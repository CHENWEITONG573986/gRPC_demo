/**
 * @file server.cc
 * @brief 第 3 章演示：服务端（与第 2 章相同的最小实现）。
 *
 * 本服务端仅用于配合客户端演示 Channel / Stub / Context 等概念，
 * 实现与第 2 章一致，注释从简。
 *
 * @author 陈维桐 <qinkili@126.com>
 */

#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "helloworld.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

namespace {

/**
 * @brief Greeter 服务实现。
 */
class GreeterServiceImpl final : public Greeter::Service {
 public:
  /**
   * @brief 实现 SayHello。
   */
  Status SayHello(ServerContext* context, const HelloRequest* request,
                  HelloReply* reply) override {
    (void)context;
    reply->set_message("Hello " + request->name());
    return Status::OK;
  }
};

}  // namespace

/**
 * @brief 程序入口。
 */
int main() {
  GreeterServiceImpl service;
  ServerBuilder builder;
  builder.AddListeningPort("0.0.0.0:50051", grpc::InsecureServerCredentials());
  builder.RegisterService(&service);
  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] listening on 0.0.0.0:50051" << std::endl;
  server->Wait();
  return 0;
}
