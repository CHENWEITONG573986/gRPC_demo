/**
 * @file greeter_client.cc
 * @brief 第 2 章：gRPC 客户端实现（Hello World）。
 *
 * 演示使用 gRPC C++ 同步 API 编写客户端：
 *   1. 用 CreateChannel 建立与服务端的连接（Channel）；
 *   2. 用生成的 Greeter::NewStub 创建桩（Stub），屏蔽网络细节；
 *   3. 构造请求，通过 Stub 调用 SayHello，像调用本地函数一样发起 RPC。
 *
 * 运行方式：
 *   ./build/greeter_client [名字]     # 名字可选，默认 "world"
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
using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

namespace {

/**
 * @brief 发起一次 SayHello 调用并打印结果。
 *
 * @param stub    客户端桩，用于发起 RPC。
 * @param name    要问候的名字。
 * @return true 表示调用成功，false 表示调用失败。
 */
bool SayHello(Greeter::Stub* stub, const std::string& name) {
  // ① 构造请求消息，填入姓名。
  HelloRequest request;
  request.set_name(name);

  // ② 响应消息，用于接收服务端返回。
  HelloReply reply;

  // ③ 客户端上下文，可配置超时、元数据、认证等（后续章节详述）。
  ClientContext context;

  // ④ 通过桩发起 RPC：把 context、请求、响应交给 Stub。
  //    这一行会阻塞，直到收到响应或发生错误——所以叫"同步"调用。
  Status status = stub->SayHello(&context, request, &reply);

  // ⑤ 根据返回状态处理结果。
  if (status.ok()) {
    std::cout << "[client] 收到回复: " << reply.message() << std::endl;
    return true;
  }
  std::cerr << "[client] RPC 失败: " << status.error_code() << " : "
            << status.error_message() << std::endl;
  return false;
}

}  // namespace

/**
 * @brief 程序入口。
 *
 * @param argc 参数个数。
 * @param argv 参数数组，argv[1] 可选，为要问候的名字。
 * @return 0 表示成功，1 表示调用失败。
 */
int main(int argc, char** argv) {
  // 目标服务器地址（与服务端监听地址对应）。
  const std::string target = "localhost:50051";

  // 从命令行读取要问候的名字，默认 "world"。
  std::string name = "world";
  if (argc > 1) {
    name = argv[1];
  }

  // ① 创建 Channel：客户端与服务的逻辑连接，封装了 TCP 连接、重连等细节。
  //    同样使用"不安全"凭据，与服务端对应。
  auto channel =
      grpc::CreateChannel(target, grpc::InsecureChannelCredentials());

  // ② 由 Channel 创建桩（Stub）。NewStub 返回的 Stub 同时提供
  //    同步与异步方法，这里直接调用其同步方法 SayHello。
  auto stub = Greeter::NewStub(channel);

  // ③ 发起调用。
  return SayHello(stub.get(), name) ? 0 : 1;
}
