/**
 * @file async_server.cc
 * @brief 第 9 章：异步服务端（基于 CompletionQueue）。
 *
 * 与同步服务端（一个 RPC 一个线程）不同，异步服务端用**单个事件循环**处理所有请求。
 * 核心机制：
 *   - 每个 RPC 对应一个 CallData 对象，维护一个简单的状态机（CREATE -> PROCESS -> FINISH）；
 *   - 通过 ServerCompletionQueue 接收"完成事件"，驱动状态机前进；
 *   - 处理完一个请求后，立即注册下一个请求（new CallData），实现循环接收。
 *
 * 状态机：
 *   CREATE  : 向框架注册"接收新请求"，等待客户端到来；
 *   PROCESS : 请求已收到，执行真正的业务逻辑；
 *   FINISH  : 写出响应并完成，随后销毁本对象。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "helloworld.grpc.pb.h"

using grpc::Server;
using grpc::ServerAsyncResponseWriter;
using grpc::ServerBuilder;
using grpc::ServerCompletionQueue;
using grpc::ServerContext;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

namespace {

class ServerImpl;  ///< 前向声明

/**
 * @brief 代表一个正在处理的 RPC 调用，维护其生命周期状态机。
 *
 * 每个 RPC 调用对应一个 CallData 实例，由事件循环驱动。
 */
class CallData {
 public:
  /**
   * @brief 构造并立即开始接收请求。
   *
   * @param service 异步服务对象。
   * @param cq      完成队列。
   */
  CallData(Greeter::AsyncService* service, ServerCompletionQueue* cq)
      : service_(service), cq_(cq), responder_(&ctx_), status_(CREATE) {
    Proceed();  ///< 立即进入 CREATE 阶段，开始接收请求
  }

  /**
   * @brief 状态机推进：根据当前状态执行对应动作。
   */
  void Proceed() {
    if (status_ == CREATE) {
      // CREATE：注册"接收新请求"，并切到 PROCESS。
      // 请求到达时，框架会往 cq_ 写入一个事件（tag = this）。
      status_ = PROCESS;
      service_->RequestSayHello(&ctx_, &request_, &responder_, cq_, cq_, this);

    } else if (status_ == PROCESS) {
      // PROCESS：请求已收到。
      // 关键：先创建下一个 CallData，保证能持续接收新请求（不会漏接）。
      new CallData(service_, cq_);

      // 执行真正的业务逻辑。
      reply_.set_message("Hello " + request_.name());
      std::cout << "[server] 异步处理: " << request_.name() << std::endl;

      // 写出响应，切到 FINISH。
      status_ = FINISH;
      responder_.Finish(reply_, Status::OK, this);

    } else {
      // FINISH：响应已写完，销毁本对象（此分支只在 status_ == FINISH 时进入）。
      delete this;
    }
  }

 private:
  Greeter::AsyncService* service_;     ///< 异步服务
  ServerCompletionQueue* cq_;          ///< 完成队列
  ServerContext ctx_;                  ///< 服务端上下文
  HelloRequest request_;               ///< 收到的请求
  HelloReply reply_;                   ///< 待返回的响应
  ServerAsyncResponseWriter<HelloReply> responder_;  ///< 异步响应写出器

  /// 调用状态机。
  enum CallStatus { CREATE, PROCESS, FINISH };
  CallStatus status_;
};

/**
 * @brief 异步服务端封装：负责构建、启动并运行事件循环。
 */
class ServerImpl {
 public:
  /// 析构：优雅关闭服务与队列。
  ~ServerImpl() {
    server_->Shutdown();
    cq_->Shutdown();
  }

  /**
   * @brief 构建并启动服务端，随后进入事件循环。
   */
  void Run() {
    const std::string server_address = "0.0.0.0:50051";

    ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());

    // 注意：gRPC 1.85 起异步服务也用 RegisterService 注册；
    // AsyncService 的构造函数已通过 MarkMethodAsync 标记方法为异步。
    builder.RegisterService(&service_);

    // 获取一个完成队列，所有完成事件都会投递到这里。
    cq_ = builder.AddCompletionQueue();

    server_ = builder.BuildAndStart();
    std::cout << "[server] 异步监听 " << server_address << std::endl;

    HandleRpcs();  ///< 进入事件循环
  }

 private:
  /**
   * @brief 事件循环：不断从完成队列取事件并驱动对应 CallData。
   */
  void HandleRpcs() {
    // 先创建第一个 CallData，开始接收第一个请求。
    new CallData(&service_, cq_.get());

    void* tag = nullptr;  ///< 事件对应的 CallData 指针
    bool ok = false;      ///< 事件是否成功

    // 无限循环，直到队列被 Shutdown。
    while (true) {
      // 阻塞等待下一个完成事件；返回 false 表示队列已关闭。
      if (!cq_->Next(&tag, &ok)) {
        break;
      }
      // ok 为 false 表示事件被取消（本示例不会发生）。
      if (!ok) {
        continue;
      }
      // 驱动对应的 CallData 状态机。
      static_cast<CallData*>(tag)->Proceed();
    }
  }

  std::unique_ptr<ServerCompletionQueue> cq_;  ///< 完成队列
  Greeter::AsyncService service_;              ///< 异步服务
  std::unique_ptr<Server> server_;             ///< 服务端
};

}  // namespace

/**
 * @brief 程序入口。
 *
 * @return 0 表示正常退出。
 */
int main() {
  ServerImpl server;
  server.Run();
  return 0;
}
