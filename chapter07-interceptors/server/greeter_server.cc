/**
 * @file greeter_server.cc
 * @brief 第 7 章：服务端拦截器示例。
 *
 * 演示如何在服务端注册一个"日志拦截器"：
 *   1. 继承 grpc::experimental::Interceptor，在 Intercept 中处理钩子点；
 *   2. 继承 ServerInterceptorFactoryInterface，在 CreateServerInterceptor 中
 *      根据 RPC 信息创建拦截器；
 *   3. 通过 ServerBuilder::experimental().SetInterceptorCreators 注册。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include <grpcpp/grpcpp.h>
#include <grpcpp/support/interceptor.h>
#include <grpcpp/support/server_interceptor.h>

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
 * @brief 服务端日志拦截器。
 *
 * 在每个 RPC 的关键节点打印日志，演示拦截器的基本用法。
 */
class LoggingServerInterceptor : public grpc::experimental::Interceptor {
 public:
  /**
   * @brief 构造拦截器。
   *
   * @param method 被拦截的方法全名（如 "/helloworld.Greeter/SayHello"）。
   */
  explicit LoggingServerInterceptor(const char* method) : method_(method) {}

  /**
   * @brief 拦截回调，由 gRPC 在每个钩子点调用。
   *
   * @param methods 提供当前批次钩子点查询与字段访问的对象。
   */
  void Intercept(grpc::experimental::InterceptorBatchMethods* methods) override {
    // 收到客户端初始元数据：此时可读取客户端发来的元数据。
    if (methods->QueryInterceptionHookPoint(
            grpc::experimental::InterceptionHookPoints::
                POST_RECV_INITIAL_METADATA)) {
      std::cout << "[server-interceptor] 收到调用: " << method_ << std::endl;

      // 读取客户端拦截器注入的元数据（见客户端代码）。
      auto* metadata = methods->GetRecvInitialMetadata();
      if (metadata->find("x-client-interceptor") != metadata->end()) {
        std::cout << "[server-interceptor] 检测到客户端拦截器注入的元数据"
                  << std::endl;
      }
    }

    // 关键：必须调用 Proceed，让 RPC 继续向下执行。
    methods->Proceed();
  }

 private:
  std::string method_;  ///< 被拦截的方法全名
};

/**
 * @brief 服务端拦截器工厂。
 *
 * 每个 RPC 到来时，gRPC 会调用 CreateServerInterceptor 创建拦截器实例。
 */
class LoggingServerInterceptorFactory
    : public grpc::experimental::ServerInterceptorFactoryInterface {
 public:
  /**
   * @brief 为某个 RPC 创建拦截器。
   *
   * @param info RPC 信息（含方法名、类型、上下文）。
   * @return 新建的拦截器（gRPC 负责释放）。
   */
  grpc::experimental::Interceptor* CreateServerInterceptor(
      grpc::experimental::ServerRpcInfo* info) override {
    return new LoggingServerInterceptor(info->method());
  }
};

/**
 * @brief Greeter 服务实现（与第 2 章相同）。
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
 *
 * @return 0 表示正常退出。
 */
int main() {
  GreeterServiceImpl service;
  ServerBuilder builder;
  builder.AddListeningPort("0.0.0.0:50051", grpc::InsecureServerCredentials());
  builder.RegisterService(&service);

  // 注册服务端拦截器工厂。
  // 注意：unique_ptr 是 move-only 类型，不能用 initializer_list 直接构造 vector，
  // 需用 push_back 逐个加入。
  std::vector<std::unique_ptr<
      grpc::experimental::ServerInterceptorFactoryInterface>>
      interceptor_creators;
  interceptor_creators.push_back(
      std::make_unique<LoggingServerInterceptorFactory>());
  builder.experimental().SetInterceptorCreators(
      std::move(interceptor_creators));

  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] 监听 0.0.0.0:50051" << std::endl;
  server->Wait();
  return 0;
}
