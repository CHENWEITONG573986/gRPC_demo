/**
 * @file greeter_server.cc
 * @brief 第 8 章：使用 TLS 加密的服务端。
 *
 * 演示用 SslServerCredentials 启动一个加密的 gRPC 服务端：
 *   1. 从文件读取服务端私钥与证书；
 *   2. 构造 SslServerCredentialsOptions 并填充密钥/证书对；
 *   3. 用 SslServerCredentials 作为监听凭据。
 *
 * 证书由 certs/gen_certs.sh 生成，证书目录通过编译宏 CERT_DIR 注入。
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
#include <grpcpp/security/server_credentials.h>

#include "helloworld.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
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

/**
 * @brief Greeter 服务实现。
 */
class GreeterServiceImpl final : public Greeter::Service {
 public:
  /**
   * @brief 实现 SayHello。
   */
  Status SayHello(ServerContext* context, const HelloRequest* request,
                  HelloReply* reply) override {
    (void)context;
    reply->set_message("Hello " + request->name());
    return Status::OK;
  }
};

}  // namespace

/**
 * @brief 程序入口。
 *
 * @return 0 表示正常退出。
 */
int main() {
  const std::string cert_dir = CERT_DIR;

  // ---- 构造 TLS 服务端凭据 ----
  grpc::SslServerCredentialsOptions options;

  // 服务端需要一对「私钥 + 证书链」。
  grpc::SslServerCredentialsOptions::PemKeyCertPair key_cert;
  key_cert.private_key = ReadFile(cert_dir + "/server.key");
  key_cert.cert_chain = ReadFile(cert_dir + "/server.crt");
  options.pem_key_cert_pairs.push_back(key_cert);

  // 若要开启双向 TLS（mTLS），可设置 client_certificate_request 并提供
  // pem_root_certs 来校验客户端证书，见 8.2 文档。
  auto creds = grpc::SslServerCredentials(options);

  GreeterServiceImpl service;
  ServerBuilder builder;

  // 监听时使用 TLS 凭据（而非 InsecureServerCredentials）。
  builder.AddListeningPort("0.0.0.0:50051", creds);
  builder.RegisterService(&service);

  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] TLS 监听 0.0.0.0:50051" << std::endl;
  server->Wait();
  return 0;
}
