/**
 * @file error_demo_client.cc
 * @brief 第 5 章：错误处理与状态码的客户端实现。
 *
 * 演示客户端如何发起调用并处理服务端返回的各种错误状态码：
 *   1. 用 status.ok() 判断成功与否；
 *   2. 用 status.error_code() 获取具体状态码；
 *   3. 用 status.error_message() 获取服务端返回的详细错误信息；
 *   4. 针对不同错误码做分支处理。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "error_demo.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using errors::DivideReply;
using errors::DivideRequest;
using errors::ErrorDemo;
using errors::GetUserRequest;
using errors::User;

namespace {

/**
 * @brief 打印一次调用的结果（统一处理 Status）。
 *
 * @param tag    场景标签，便于阅读输出。
 * @param status 调用返回的状态。
 */
void PrintStatus(const std::string& tag, const Status& status) {
  if (status.ok()) {
    std::cout << "[" << tag << "] ✅ 成功" << std::endl;
  } else {
    // error_code() 返回 grpc::StatusCode 枚举；error_message() 返回服务端填写的详情。
    std::cout << "[" << tag << "] ❌ 失败，状态码 = " << status.error_code()
              << "，信息 = " << status.error_message() << std::endl;
  }
}

/**
 * @brief 演示 INVALID_ARGUMENT（除数为 0）。
 */
void DemoInvalidArgument(ErrorDemo::Stub* stub) {
  std::cout << "\n===== 1. INVALID_ARGUMENT（参数错误） =====" << std::endl;

  // 合法除法
  {
    DivideRequest request;
    request.set_a(10);
    request.set_b(2);
    DivideReply reply;
    ClientContext context;
    Status status = stub->Divide(&context, request, &reply);
    PrintStatus("10/2", status);
  }

  // 除数为 0
  {
    DivideRequest request;
    request.set_a(10);
    request.set_b(0);
    DivideReply reply;
    ClientContext context;
    Status status = stub->Divide(&context, request, &reply);
    PrintStatus("10/0", status);
  }
}

/**
 * @brief 演示 NOT_FOUND（资源不存在）。
 */
void DemoNotFound(ErrorDemo::Stub* stub) {
  std::cout << "\n===== 2. NOT_FOUND（资源不存在） =====" << std::endl;

  // 查询存在的用户
  {
    GetUserRequest request;
    request.set_name("alice");
    User reply;
    ClientContext context;
    Status status = stub->GetUser(&context, request, &reply);
    if (status.ok()) {
      std::cout << "[查询 alice] ✅ 成功，年龄 = " << reply.age() << std::endl;
    }
  }

  // 查询不存在的用户
  {
    GetUserRequest request;
    request.set_name("bob");
    User reply;
    ClientContext context;
    Status status = stub->GetUser(&context, request, &reply);
    PrintStatus("查询 bob", status);
  }
}

/**
 * @brief 演示 ALREADY_EXISTS（资源冲突）与针对错误码的分支处理。
 */
void DemoAlreadyExists(ErrorDemo::Stub* stub) {
  std::cout << "\n===== 3. ALREADY_EXISTS（资源已存在） =====" << std::endl;

  // 第一次创建 bob：应成功
  User bob;
  bob.set_name("bob");
  bob.set_age(25);

  {
    User reply;
    ClientContext context;
    Status status = stub->CreateUser(&context, bob, &reply);
    PrintStatus("首次创建 bob", status);
  }

  // 第二次创建 bob：应返回 ALREADY_EXISTS
  {
    User reply;
    ClientContext context;
    Status status = stub->CreateUser(&context, bob, &reply);

    // 针对具体错误码做分支处理，这是生产代码的常见写法。
    if (status.ok()) {
      std::cout << "[再次创建 bob] ✅ 成功" << std::endl;
    } else if (status.error_code() == grpc::StatusCode::ALREADY_EXISTS) {
      std::cout << "[再次创建 bob] ⚠️ 用户已存在，跳过" << std::endl;
    } else {
      std::cout << "[再次创建 bob] ❌ 其他错误: " << status.error_message()
                << std::endl;
    }
  }

  // 创建名字为空的用户：应返回 INVALID_ARGUMENT
  {
    User empty;
    User reply;
    ClientContext context;
    Status status = stub->CreateUser(&context, empty, &reply);
    PrintStatus("创建空名用户", status);
  }
}

}  // namespace

/**
 * @brief 程序入口：依次演示各类错误。
 *
 * @return 0 表示成功。
 */
int main() {
  auto channel =
      grpc::CreateChannel("localhost:50051", grpc::InsecureChannelCredentials());
  auto stub = ErrorDemo::NewStub(channel);

  DemoInvalidArgument(stub.get());
  DemoNotFound(stub.get());
  DemoAlreadyExists(stub.get());

  return 0;
}
