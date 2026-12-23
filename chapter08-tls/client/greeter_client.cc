/**
 * @file greeter_client.cc
 * @brief 第 8 章：使用 TLS 加密的客户端。
 *
 * 演示用 SslCredentials 连接一个加密的 gRPC 服务端：
 *   1. 从文件读取 CA 根证书；
 *   2. 用 SslCredentialsOptions 指定信任的根证书；
 *   3. 用 SslCredentials 创建加密 Channel。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include <grpcpp/grpcpp.h>
#include <grpcpp/security/credentials.h>

#include "helloworld.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

// 证书目录：由 CMake 通过编译宏注入（见 CMakeLists.txt）。
#ifndef CERT_DIR
#define CERT_DIR "certs"
#endif

namespace {

/**
 * @brief 读取整个文本文件为字符串。
 *
 * @param path 文件路径。
 * @return 文件内容。
 */
std::string ReadFile(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    std::cerr << "[error] 无法打开文件: " << path << std::endl;
    return "";
  }
  std::ostringstream ss;
  ss << in.rdbuf();
  return ss.str();
}

}  // namespace

/**
 * @brief 程序入口。
 *
 * @param argc 参数个数。
 * @param argv 参数数组，argv[1] 可选，为要问候的名字。
 * @return 0 表示成功，1 表示失败。
 */
int main(int argc, char** argv) {
  std::string name = "world";
  if (argc > 1) {
    name = argv[1];
  }

  const std::string cert_dir = CERT_DIR;

  // ---- 构造 TLS 客户端凭据 ----
  grpc::SslCredentialsOptions options;
  // 客户端信任的根证书：用它校验服务端证书是否可信。
  options.pem_root_certs = ReadFile(cert_dir + "/ca.crt");

  auto creds = grpc::SslCredentials(options);

  // 用 TLS 凭据创建加密 Channel。目标地址用 "localhost"（需与证书 SAN 一致）。
  auto channel = grpc::CreateChannel("localhost:50051", creds);

  auto stub = Greeter::NewStub(channel);

  HelloRequest request;
  request.set_name(name);
  HelloReply reply;
  ClientContext context;

  Status status = stub->SayHello(&context, request, &reply);
  if (status.ok()) {
    std::cout << "[client] 收到回复: " << reply.message() << std::endl;
    return 0;
  }
  std::cerr << "[client] RPC 失败: " << status.error_code() << " : "
            << status.error_message() << std::endl;
  return 1;
}
