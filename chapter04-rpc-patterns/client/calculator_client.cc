/**
 * @file calculator_client.cc
 * @brief 第 4 章：四种 RPC 模式的客户端实现。
 *
 * 依次演示四种 RPC 的客户端调用方式：
 *   1. 一元 RPC（Add）：同步调用，与第 2 章相同；
 *   2. 服务端流式（PrimeFactors）：用 ClientReader 逐个读取；
 *   3. 客户端流式（Average）：用 ClientWriter 逐个写入；
 *   4. 双向流式（RunningSum）：用 ClientReaderWriter 并借助线程边写边读。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>
#include <thread>

#include <grpcpp/grpcpp.h>

#include "calculator.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using calculator::Calculator;
using calculator::Number;
using calculator::Result;
using calculator::TwoNumbers;

namespace {

/**
 * @brief ① 一元 RPC：调用 Add。
 *
 * @param stub 客户端桩。
 */
void RunUnary(Calculator::Stub* stub) {
  std::cout << "\n===== ① 一元 RPC (Add) =====" << std::endl;

  TwoNumbers request;
  request.set_a(12);
  request.set_b(30);

  Result reply;
  ClientContext context;

  Status status = stub->Add(&context, request, &reply);
  if (status.ok()) {
    std::cout << "结果: " << reply.message() << std::endl;
  } else {
    std::cout << "失败: " << status.error_message() << std::endl;
  }
}

/**
 * @brief ② 服务端流式：调用 PrimeFactors 并逐个读取因子。
 *
 * @param stub 客户端桩。
 */
void RunServerStreaming(Calculator::Stub* stub) {
  std::cout << "\n===== ② 服务端流式 (PrimeFactors) =====" << std::endl;

  Number request;
  request.set_value(120);  // 120 = 2*2*2*3*5

  ClientContext context;
  // 调用返回一个 reader，通过它逐个读取服务端写出的响应。
  std::unique_ptr<grpc::ClientReader<Number>> reader =
      stub->PrimeFactors(&context, request);

  std::cout << "120 的质因数: ";
  Number factor;
  // Read 返回 false 表示流结束。
  while (reader->Read(&factor)) {
    std::cout << factor.value() << " ";
  }
  std::cout << std::endl;

  // 流结束后，必须调用 Finish 获取最终状态。
  Status status = reader->Finish();
  if (!status.ok()) {
    std::cout << "流式调用失败: " << status.error_message() << std::endl;
  }
}

/**
 * @brief ③ 客户端流式：调用 Average，写入一串数后取平均值。
 *
 * @param stub 客户端桩。
 */
void RunClientStreaming(Calculator::Stub* stub) {
  std::cout << "\n===== ③ 客户端流式 (Average) =====" << std::endl;

  Result reply;
  ClientContext context;
  // 调用返回一个 writer，通过它逐个写入请求。
  std::unique_ptr<grpc::ClientWriter<Number>> writer =
      stub->Average(&context, &reply);

  // 写入若干数字。
  const int numbers[] = {10, 20, 30, 40};
  for (int n : numbers) {
    Number number;
    number.set_value(n);
    if (!writer->Write(number)) {
      std::cout << "写入失败，流已中断" << std::endl;
      break;
    }
    std::cout << "写入: " << n << std::endl;
  }

  // 告诉服务端"我已写完"，否则服务端会一直等待更多数据。
  writer->WritesDone();

  // 等待服务端返回最终结果。
  Status status = writer->Finish();
  if (status.ok()) {
    std::cout << "结果: " << reply.message() << std::endl;
  } else {
    std::cout << "失败: " << status.error_message() << std::endl;
  }
}

/**
 * @brief ④ 双向流式：调用 RunningSum，边写边读。
 *
 * @param stub 客户端桩。
 */
void RunBidirectionalStreaming(Calculator::Stub* stub) {
  std::cout << "\n===== ④ 双向流式 (RunningSum) =====" << std::endl;

  ClientContext context;
  // 双向流：得到一个既可读又可写的流对象。
  std::shared_ptr<grpc::ClientReaderWriter<Number, Result>> stream =
      stub->RunningSum(&context);

  // 开一个线程专门读取服务端返回，主线程负责写入，
  // 从而真正实现"边写边读"的双向通信。
  std::thread reader([stream]() {
    Result result;
    while (stream->Read(&result)) {
      std::cout << "  收到: " << result.message() << std::endl;
    }
  });

  // 主线程写入一串数。
  const int numbers[] = {1, 2, 3, 4, 5};
  for (int n : numbers) {
    Number number;
    number.set_value(n);
    stream->Write(number);
    std::cout << "发送: " << n << std::endl;
  }

  // 写完，通知服务端。
  stream->WritesDone();

  // 等待读线程结束。
  reader.join();

  // 获取最终状态。
  Status status = stream->Finish();
  if (!status.ok()) {
    std::cout << "双向流调用失败: " << status.error_message() << std::endl;
  }
}

}  // namespace

/**
 * @brief 程序入口：依次演示四种 RPC 模式。
 *
 * @return 0 表示成功。
 */
int main() {
  auto channel =
      grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials());
  auto stub = Calculator::NewStub(channel);

  RunUnary(stub.get());
  RunServerStreaming(stub.get());
  RunClientStreaming(stub.get());
  RunBidirectionalStreaming(stub.get());

  return 0;
}
