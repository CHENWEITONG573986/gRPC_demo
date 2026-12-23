/**
 * @file greeter_client.cc
 * @brief 第 7 章：客户端拦截器示例。
 *
 * 演示如何在客户端注册拦截器：
 *   1. 继承 grpc::experimental::Interceptor；
 *   2. 继承 ClientInterceptorFactoryInterface；
 *   3. 用 grpc::experimental::CreateCustomChannelWithInterceptors 创建带拦截器的 Channel。
 *
 * 本示例的客户端拦截器会在发送前注入一个元数据键值对，服务端拦截器可观察到它。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include <grpcpp/grpcpp.h>
#include <grpcpp/support/client_interceptor.h>
#include <grpcpp/support/interceptor.h>

#include "helloworld.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

namespace {

/**
 * @brief 客户端日志拦截器。
 *
 * 在发送前打印日志，并注入一个自定义元数据。
 */
class LoggingClientInterceptor : public grpc::experimental::Interceptor {
 public:
  /**
   * @brief 构造拦截器。
   *
   * @param method 被拦截的方法全名。
   */
  explicit LoggingClientInterceptor(const char* method) : method_(method) {}

  /**
   * @brief 拦截回调。
   *
   * @param methods 提供钩子点查询与字段访问的对象。
   */
  void Intercept(grpc::experimental::InterceptorBatchMethods* methods) override {
    // 发送初始元数据之前：可打印日志、修改/注入元数据。
    if (methods->QueryInterceptionHookPoint(
            grpc::experimental::InterceptionHookPoints::
                PRE_SEND_INITIAL_METADATA)) {
      std::cout << "[client-interceptor] 发起调用: " << method_ << std::endl;

      // 注入一个自定义元数据键值对。
      methods->GetSendInitialMetadata()->insert(
          std::make_pair("x-client-interceptor", "yes"));
    }

    // 继续执行。
    methods->Proceed();
  }

 private:
  std::string method_;  ///< 被拦截的方法全名
};

/**
 * @brief 客户端拦截器工厂。
 */
class LoggingClientInterceptorFactory
    : public grpc::experimental::ClientInterceptorFactoryInterface {
 public:
  /**
   * @brief 为某个 RPC 创建拦截器。
   *
   * @param info RPC 信息。
   * @return 新建的拦截器（gRPC 负责释放）。
   */
  grpc::experimental::Interceptor* CreateClientInterceptor(
      grpc::experimental::ClientRpcInfo* info) override {
    return new LoggingClientInterceptor(info->method());
  }
};

}  // namespace

/**
 * @brief 程序入口。
 *
 * @param argc 参数个数。
 * @param argv 参数数组。
 * @return 0 表示成功。
 */
int main(int argc, char** argv) {
  std::string name = "world";
  if (argc > 1) {
    name = argv[1];
  }

  // 创建带拦截器的 Channel。
  // 注意：unique_ptr 是 move-only 类型，不能用 initializer_list 直接构造 vector，
  // 需用 push_back 逐个加入。
  std::vector<std::unique_ptr<
      grpc::experimental::ClientInterceptorFactoryInterface>>
      interceptor_creators;
  interceptor_creators.push_back(
      std::make_unique<LoggingClientInterceptorFactory>());

  auto channel = grpc::experimental::CreateCustomChannelWithInterceptors(
      "localhost:50051", grpc::InsecureChannelCredentials(),
      grpc::ChannelArguments(), std::move(interceptor_creators));

  auto stub = Greeter::NewStub(channel);

  HelloRequest request;
  request.set_name(name);
  HelloReply reply;
  ClientContext context;

  Status status = stub->SayHello(&context, request, &reply);
  if (status.ok()) {
    std::cout << "[client] 收到回复: " << reply.message() << std::endl;
  } else {
    std::cerr << "[client] RPC 失败: " << status.error_message() << std::endl;
    return 1;
  }
  return 0;
}
