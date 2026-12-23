/**
 * @file error_demo_server.cc
 * @brief 第 5 章：错误处理与状态码的服务端实现。
 *
 * 演示如何在服务端返回不同的 grpc::StatusCode：
 *   - Divide   ：除数为 0 → INVALID_ARGUMENT
 *   - GetUser  ：用户不存在 → NOT_FOUND
 *   - CreateUser：用户已存在 → ALREADY_EXISTS；名字为空 → INVALID_ARGUMENT
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <string>

#include <grpcpp/grpcpp.h>

#include "error_demo.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using errors::DivideReply;
using errors::DivideRequest;
using errors::ErrorDemo;
using errors::GetUserRequest;
using errors::User;

namespace {

/**
 * @brief 错误演示服务实现。
 *
 * 内部维护一个"用户表"，用于演示 NOT_FOUND / ALREADY_EXISTS 等错误。
 * 由于 gRPC 服务端会并发调用这些方法，用一个互斥锁保护共享数据。
 */
class ErrorDemoServiceImpl final : public ErrorDemo::Service {
 public:
  /**
   * @brief 构造时预置一个用户 alice，便于演示"已存在"的情况。
   */
  ErrorDemoServiceImpl() {
    users_["alice"] = 30;
  }

  /**
   * @brief 除法：除数为 0 返回 INVALID_ARGUMENT。
   *
   * @param context 服务端上下文。
   * @param request 请求（被除数 a、除数 b）。
   * @param reply   响应（商）。
   * @return OK 或 INVALID_ARGUMENT。
   */
  Status Divide(ServerContext* context, const DivideRequest* request,
                DivideReply* reply) override {
    (void)context;

    // 参数校验：除数为 0 是非法参数。
    if (request->b() == 0) {
      // 返回带错误码和详细信息的 Status。
      return Status(grpc::StatusCode::INVALID_ARGUMENT,
                    "除数不能为 0");
    }

    reply->set_result(static_cast<double>(request->a()) / request->b());
    return Status::OK;
  }

  /**
   * @brief 查询用户：不存在返回 NOT_FOUND。
   *
   * @param context 服务端上下文。
   * @param request 请求（用户名）。
   * @param reply   响应（用户信息）。
   * @return OK 或 NOT_FOUND。
   */
  Status GetUser(ServerContext* context, const GetUserRequest* request,
                 User* reply) override {
    (void)context;

    std::lock_guard<std::mutex> lock(mutex_);
    auto it = users_.find(request->name());
    if (it == users_.end()) {
      return Status(grpc::StatusCode::NOT_FOUND,
                    "用户不存在: " + request->name());
    }

    reply->set_name(it->first);
    reply->set_age(it->second);
    return Status::OK;
  }

  /**
   * @brief 创建用户：名字为空返回 INVALID_ARGUMENT，已存在返回 ALREADY_EXISTS。
   *
   * @param context 服务端上下文。
   * @param request 请求（要创建的用户）。
   * @param reply   响应（创建成功的用户）。
   * @return OK / INVALID_ARGUMENT / ALREADY_EXISTS。
   */
  Status CreateUser(ServerContext* context, const User* request,
                    User* reply) override {
    (void)context;

    // 参数校验：名字为空。
    if (request->name().empty()) {
      return Status(grpc::StatusCode::INVALID_ARGUMENT, "用户名不能为空");
    }

    std::lock_guard<std::mutex> lock(mutex_);
    if (users_.count(request->name()) > 0) {
      return Status(grpc::StatusCode::ALREADY_EXISTS,
                    "用户已存在: " + request->name());
    }

    users_[request->name()] = request->age();
    reply->set_name(request->name());
    reply->set_age(request->age());
    std::cout << "[server] 创建用户: " << request->name() << std::endl;
    return Status::OK;
  }

 private:
  std::map<std::string, int> users_;  ///< 用户名 -> 年龄
  std::mutex mutex_;                  ///< 保护 users_ 的互斥锁
};

}  // namespace

/**
 * @brief 程序入口：启动服务端。
 *
 * @return 0 表示正常退出。
 */
int main() {
  ErrorDemoServiceImpl service;
  ServerBuilder builder;
  builder.AddListeningPort("0.0.0.0:50051", grpc::InsecureServerCredentials());
  builder.RegisterService(&service);
  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] 监听 0.0.0.0:50051" << std::endl;
  server->Wait();
  return 0;
}
