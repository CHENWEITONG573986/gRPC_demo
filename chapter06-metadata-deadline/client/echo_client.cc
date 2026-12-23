/**
 * @file echo_client.cc
 * @brief 第 6 章：元数据 / 截止时间 / 取消的客户端实现。
 *
 * 依次演示：
 *   1. 元数据：通过 AddMetadata 发送自定义请求头，并读取尾部元数据；
 *   2. 截止时间：设置较短的 deadline，观察 DEADLINE_EXCEEDED；
 *   3. 取消：在另一线程调用慢速方法，主线程稍后 TryCancel，观察 CANCELLED。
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

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using echo::Echo;
using echo::EchoReply;
using echo::EchoRequest;

namespace {

/**
 * @brief ① 演示元数据：发送请求头、读取尾部元数据。
 *
 * @param stub 客户端桩。
 */
void DemoMetadata(Echo::Stub* stub) {
  std::cout << "\n===== ① 元数据 (Metadata) =====" << std::endl;

  EchoRequest request;
  request.set_message("hello metadata");
  EchoReply reply;
  ClientContext context;

  // ---- 发送自定义元数据 ----
  context.AddMetadata("client-name", "demo-client");
  context.AddMetadata("authorization", "Bearer token123");

  Status status = stub->UnaryEcho(&context, request, &reply);
  if (!status.ok()) {
    std::cout << "失败: " << status.error_message() << std::endl;
    return;
  }
  std::cout << "回复: " << reply.message() << std::endl;

  // ---- 读取服务端返回的尾部元数据 ----
  const auto& trailing = context.GetServerTrailingMetadata();
  for (const auto& [key, value] : trailing) {
    std::cout << "  尾部元数据: " << key << " = "
              << std::string(value.data(), value.size()) << std::endl;
  }
}

/**
 * @brief ② 演示截止时间：设置 1 秒超时，服务端耗时 10 秒。
 *
 * @param stub 客户端桩。
 */
void DemoDeadline(Echo::Stub* stub) {
  std::cout << "\n===== ② 截止时间 (Deadline) =====" << std::endl;

  EchoRequest request;
  request.set_message("hello deadline");
  EchoReply reply;
  ClientContext context;

  // 设置 1 秒截止时间：超过后本次调用返回 DEADLINE_EXCEEDED。
  context.set_deadline(std::chrono::system_clock::now() +
                       std::chrono::seconds(1));

  auto begin = std::chrono::steady_clock::now();
  Status status = stub->SlowEcho(&context, request, &reply);
  auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::steady_clock::now() - begin);

  if (!status.ok()) {
    std::cout << "失败，状态码 = " << status.error_code()
              << "，信息 = " << status.error_message() << "，耗时 "
              << elapsed.count() << " ms" << std::endl;
  } else {
    std::cout << "回复: " << reply.message() << std::endl;
  }
}

/**
 * @brief ③ 演示取消：后台线程调用慢速方法，主线程 1 秒后取消。
 *
 * @param stub 客户端桩。
 */
void DemoCancellation(Echo::Stub* stub) {
  std::cout << "\n===== ③ 取消 (Cancellation) =====" << std::endl;

  EchoRequest request;
  request.set_message("hello cancel");
  EchoReply reply;
  ClientContext context;

  // 后台线程发起慢速调用（阻塞约 10 秒）。
  Status status;
  std::thread worker([&]() { status = stub->SlowEcho(&context, request, &reply); });

  // 主线程等待 1 秒后取消调用。
  std::this_thread::sleep_for(std::chrono::seconds(1));
  std::cout << "主线程：发起取消..." << std::endl;
  context.TryCancel();

  // 等待后台线程结束。
  worker.join();

  if (!status.ok()) {
    std::cout << "失败，状态码 = " << status.error_code()
              << "，信息 = " << status.error_message() << std::endl;
  } else {
    std::cout << "回复: " << reply.message() << std::endl;
  }
}

}  // namespace

/**
 * @brief 程序入口。
 *
 * @return 0 表示成功。
 */
int main() {
  auto channel =
      grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials());
  auto stub = Echo::NewStub(channel);

  DemoMetadata(stub.get());
  DemoDeadline(stub.get());
  DemoCancellation(stub.get());

  return 0;
}
