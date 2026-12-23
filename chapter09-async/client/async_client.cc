/**
 * @file async_client.cc
 * @brief 第 9 章：异步客户端（基于 CompletionQueue）。
 *
 * 演示用 CompletionQueue 发起异步一元调用：
 *   1. stub->AsyncSayHello 立即返回一个 reader（不阻塞）；
 *   2. 调用 reader->Finish 注册"完成回调"，并传入一个 tag 标识；
 *   3. 在 cq.Next 上阻塞等待，直到该 tag 对应的完成事件到达。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "helloworld.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::CompletionQueue;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

namespace {

/**
 * @brief 异步客户端封装。
 */
class GreeterClient {
 public:
  /**
   * @brief 构造客户端。
   *
   * @param channel 连接通道。
   */
  explicit GreeterClient(const std::shared_ptr<Channel>& channel)
      : stub_(Greeter::NewStub(channel)) {}

  /**
   * @brief 异步调用 SayHello 并返回结果。
   *
   * @param user 要问候的名字。
   * @return 服务端返回的消息（失败时返回错误提示）。
   */
  std::string SayHello(const std::string& user) {
    // 准备请求、响应、上下文与状态。
    HelloRequest request;
    request.set_name(user);
    HelloReply reply;
    ClientContext context;
    Status status;

    // ① 异步发起调用：AsyncSayHello 立即返回一个 reader，不阻塞当前线程。
    //    reader 由 unique_ptr 管理，避免泄漏。
    std::unique_ptr<grpc::ClientAsyncResponseReader<HelloReply>> rpc(
        stub_->AsyncSayHello(&context, request, &cq_));

    // ② 注册完成回调：请求/响应完成后，框架会往 cq_ 写入一个 tag 为 (void*)1 的事件。
    rpc->Finish(&reply, &status, static_cast<void*>(this));

    // ③ 阻塞等待完成事件。
    void* got_tag = nullptr;
    bool ok = false;
    if (!cq_.Next(&got_tag, &ok) || !ok ||
        got_tag != static_cast<void*>(this)) {
      return "异步调用失败（完成队列异常）";
    }

    // ④ 处理结果。
    if (status.ok()) {
      return reply.message();
    }
    return "RPC 失败: " + status.error_message();
  }

 private:
  CompletionQueue cq_;                 ///< 完成队列
  std::unique_ptr<Greeter::Stub> stub_;  ///< 客户端桩
};

}  // namespace

/**
 * @brief 程序入口：发起多次异步调用。
 *
 * @return 0 表示成功。
 */
int main() {
  auto channel =
      grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials());
  GreeterClient client(channel);

  // 依次异步调用三次。
  for (const std::string& name : {"world", "async", "陈维桐"}) {
    std::cout << "[client] " << client.SayHello(name) << std::endl;
  }

  return 0;
}
