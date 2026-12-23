/**
 * @file calculator_server.cc
 * @brief 第 4 章：四种 RPC 模式的服务端实现。
 *
 * 演示四种 RPC 在服务端的实现方式：
 *   1. 一元 RPC（Add）：普通签名，返回一次结果；
 *   2. 服务端流式（PrimeFactors）：用 ServerWriter 多次写出；
 *   3. 客户端流式（Average）：用 ServerReader 循环读取直到流结束；
 *   4. 双向流式（RunningSum）：用 ServerReaderWriter 边读边写。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "calculator.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::ServerReader;
using grpc::ServerReaderWriter;
using grpc::ServerWriter;
using grpc::Status;
using calculator::Calculator;
using calculator::Number;
using calculator::Result;
using calculator::TwoNumbers;

namespace {

/**
 * @brief 计算器服务实现，演示四种 RPC 模式。
 */
class CalculatorServiceImpl final : public Calculator::Service {
 public:
  /**
   * @brief ① 一元 RPC：两数相加。
   *
   * 一元 RPC 与普通函数最像：收一个请求、回一个响应。
   *
   * @param context 服务端上下文。
   * @param request 请求（两个加数）。
   * @param reply   响应（结果）。
   * @return Status::OK。
   */
  Status Add(ServerContext* context, const TwoNumbers* request,
             Result* reply) override {
    (void)context;
    int sum = request->a() + request->b();
    reply->set_value(sum);
    reply->set_message(std::to_string(request->a()) + " + " +
                       std::to_string(request->b()) + " = " +
                       std::to_string(sum));
    std::cout << "[server] Add: " << reply->message() << std::endl;
    return Status::OK;
  }

  /**
   * @brief ② 服务端流式：分解质因数，逐个写出因子。
   *
   * 客户端发一个 Number，服务端通过 writer 连续写出多个因子。
   *
   * @param context 服务端上下文。
   * @param request 请求（待分解的整数）。
   * @param writer  用于向客户端流式写响应的对象。
   * @return Status::OK。
   */
  Status PrimeFactors(ServerContext* context, const Number* request,
                      ServerWriter<Number>* writer) override {
    (void)context;
    int n = request->value();

    // 从 2 开始试除，逐个找出质因子并写出。
    for (int k = 2; n > 1; ++k) {
      while (n % k == 0) {
        Number factor;
        factor.set_value(k);
        writer->Write(factor);  // 写出一个因子（可多次调用）
        n /= k;
      }
    }
    std::cout << "[server] PrimeFactors done for " << request->value()
              << std::endl;
    return Status::OK;
  }

  /**
   * @brief ③ 客户端流式：计算客户端发来的一串数的平均值。
   *
   * 客户端流式发送多个 Number，服务端逐个读取，最后返回一个 Result。
   *
   * @param context 服务端上下文。
   * @param reader  用于从客户端流式读取请求的对象。
   * @param reply   响应（平均值）。
   * @return Status::OK；若未收到任何数则返回 INVALID_ARGUMENT。
   */
  Status Average(ServerContext* context, ServerReader<Number>* reader,
                 Result* reply) override {
    (void)context;
    long long sum = 0;  ///< 累加和
    int count = 0;      ///< 已收到的数字个数

    Number number;
    // Read 返回 false 表示流已结束（客户端调用 WritesDone）。
    while (reader->Read(&number)) {
      sum += number.value();
      ++count;
    }

    if (count == 0) {
      // 没有收到任何数据，返回错误（错误处理详见第 5 章）。
      return Status(grpc::StatusCode::INVALID_ARGUMENT,
                    "未收到任何数字");
    }

    reply->set_value(static_cast<int>(sum / count));
    reply->set_message("共 " + std::to_string(count) + " 个数，平均值 = " +
                       std::to_string(sum / count));
    std::cout << "[server] Average: " << reply->message() << std::endl;
    return Status::OK;
  }

  /**
   * @brief ④ 双向流式：边读边计算"前缀和"并流式返回。
   *
   * 客户端与服务端各自独立地发送消息：服务端每收到一个数，就返回当前累计和。
   *
   * @param context 服务端上下文。
   * @param stream  读写流，W 为写出类型(Result)，R 为读入类型(Number)。
   * @return Status::OK。
   */
  Status RunningSum(ServerContext* context,
                    ServerReaderWriter<Result, Number>* stream) override {
    (void)context;
    int sum = 0;  ///< 累计和

    Number number;
    // 循环读取客户端发来的每个数。
    while (stream->Read(&number)) {
      sum += number.value();

      Result result;
      result.set_value(sum);
      result.set_message("累计和 = " + std::to_string(sum));

      stream->Write(result);  // 每收到一个数，立即回一个累计和
    }
    std::cout << "[server] RunningSum finished, final sum = " << sum
              << std::endl;
    return Status::OK;
  }
};

}  // namespace

/**
 * @brief 程序入口：启动服务端。
 *
 * @return 0 表示正常退出。
 */
int main() {
  CalculatorServiceImpl service;
  ServerBuilder builder;
  builder.AddListeningPort("0.0.0.0:50051", grpc::InsecureServerCredentials());
  builder.RegisterService(&service);
  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] 监听 0.0.0.0:50051" << std::endl;
  server->Wait();
  return 0;
}
