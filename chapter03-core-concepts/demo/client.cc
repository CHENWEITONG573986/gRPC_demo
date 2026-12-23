/**
 * @file client.cc
 * @brief 第 3 章演示：客户端，集中演示核心概念。
 *
 * 依次演示:
 *   1. Channel 的惰性连接与状态查询（GetState / WaitForConnected）；
 *   2. 用 NewStub 创建 Stub 并发起同步调用；
 *   3. 用 ClientContext 设置超时（deadline）。
 *
 * 注：gRPC 1.85 起已移除 NewBlockingStub，统一使用 NewStub，
 *     其返回的 Stub 同时提供同步与异步方法。
 *
 * @author 陈维桐 <qinkili@126.com>
 */

#include <chrono>
#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "helloworld.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

namespace {

/**
 * @brief 演示 Channel 的连接状态。
 *
 * @param channel 已创建的 Channel。
 */
void DemoChannelState(const std::shared_ptr<Channel>& channel) {
  std::cout << "===== 1. Channel 连接状态 =====" << std::endl;

  // 刚创建时，连接尚未建立，通常为 IDLE。
  std::cout << "初始状态: " << channel->GetState(false) << std::endl;

  // 阻塞最多 2 秒，等待连接就绪。
  bool connected = channel->WaitForConnected(
      std::chrono::system_clock::now() + std::chrono::seconds(2));

  std::cout << "等待后就绪? " << (connected ? "是" : "否") << std::endl;
  std::cout << "当前状态: " << channel->GetState(false) << std::endl;
}

/**
 * @brief 演示用 NewStub 发起一次同步调用（不设超时）。
 *
 * @param stub 由 NewStub 创建的 Stub。
 * @param name 问候名字。
 */
void DemoSyncCall(Greeter::Stub* stub, const std::string& name) {
  std::cout << "===== 2. NewStub 同步调用 =====" << std::endl;

  HelloRequest request;
  request.set_name(name);
  HelloReply reply;
  ClientContext context;

  // 直接调用 Stub 的同步方法，阻塞直到返回。
  Status status = stub->SayHello(&context, request, &reply);
  std::cout << (status.ok() ? "成功: " + reply.message()
                            : "失败: " + status.error_message())
            << std::endl;
}

/**
 * @brief 演示用 ClientContext 设置超时后的同步调用。
 *
 * @param stub 由 NewStub 创建的 Stub。
 * @param name 问候名字。
 */
void DemoDeadline(Greeter::Stub* stub, const std::string& name) {
  std::cout << "===== 3. 设置超时(deadline) =====" << std::endl;

  HelloRequest request;
  request.set_name(name);
  HelloReply reply;
  ClientContext context;

  // 设置 3 秒超时：超过则本次调用返回 DEADLINE_EXCEEDED。
  context.set_deadline(std::chrono::system_clock::now() +
                       std::chrono::seconds(3));

  Status status = stub->SayHello(&context, request, &reply);
  std::cout << (status.ok() ? "成功: " + reply.message()
                            : "失败: " + status.error_message())
            << std::endl;
}

}  // namespace

/**
 * @brief 程序入口。
 *
 * @return 0 表示成功。
 */
int main() {
  // 创建 Channel（惰性，不立即连接）。
  auto channel =
      grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials());

  // 1. 演示 Channel 状态。
  DemoChannelState(channel);

  // 2. 创建 Stub（gRPC 1.85 起统一用 NewStub）。
  auto stub = Greeter::NewStub(channel);

  // 3. 演示同步调用与超时。
  DemoSyncCall(stub.get(), "sync");
  DemoDeadline(stub.get(), "deadline");

  return 0;
}
