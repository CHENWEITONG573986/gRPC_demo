/**
 * @file bookstore_server.cc
 * @brief 第 10 章：综合实战项目——书店服务端。
 *
 * 综合运用：
 *   - 元数据认证（读取 authorization 令牌）；
 *   - 一元 RPC（GetBook / CreateBook / DeleteBook）；
 *   - 服务端流式（ListBooks）；
 *   - 客户端流式（BatchCreateBooks）；
 *   - 错误处理（NOT_FOUND / ALREADY_EXISTS / INVALID_ARGUMENT / UNAUTHENTICATED）。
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

#include "bookstore.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::ServerReader;
using grpc::ServerWriter;
using grpc::Status;
using bookstore::BatchCreateResponse;
using bookstore::Book;
using bookstore::Bookstore;
using bookstore::CreateBookRequest;
using bookstore::DeleteBookRequest;
using bookstore::DeleteBookResponse;
using bookstore::GetBookRequest;
using bookstore::ListBooksRequest;

namespace {

/// 认证令牌（演示用，生产环境应使用更安全的方式）。
constexpr char kAuthToken[] = "Bearer demo-token";

/**
 * @brief 构造一个 Book 消息（protobuf 消息不支持花括号聚合初始化）。
 *
 * @param isbn   ISBN。
 * @param title  书名。
 * @param author 作者。
 * @param price  价格。
 * @return 填充好的 Book。
 */
Book MakeBook(const std::string& isbn, const std::string& title,
              const std::string& author, double price) {
  Book book;
  book.set_isbn(isbn);
  book.set_title(title);
  book.set_author(author);
  book.set_price(price);
  return book;
}

/**
 * @brief 书店服务实现。
 *
 * 内部用 map 存储书籍，用互斥锁保护并发访问。
 */
class BookstoreServiceImpl final : public Bookstore::Service {
 public:
  /**
   * @brief 构造时预置几本书，便于演示查询/冲突场景。
   */
  BookstoreServiceImpl() {
    books_["978-1"] = MakeBook("978-1", "C++ Primer", "Stanley", 128.0);
    books_["978-2"] = MakeBook("978-2", "Effective C++", "Meyers", 98.0);
  }

  /**
   * @brief 查询单本书。
   */
  Status GetBook(ServerContext* context, const GetBookRequest* request,
                 Book* reply) override {
    // 认证检查（演示元数据认证）。
    Status auth = Authorize(context);
    if (!auth.ok()) return auth;

    std::lock_guard<std::mutex> lock(mutex_);
    auto it = books_.find(request->isbn());
    if (it == books_.end()) {
      return Status(grpc::StatusCode::NOT_FOUND,
                    "书籍不存在: " + request->isbn());
    }
    *reply = it->second;
    return Status::OK;
  }

  /**
   * @brief 列出所有书（服务端流式）。
   */
  Status ListBooks(ServerContext* context, const ListBooksRequest* request,
                   ServerWriter<Book>* writer) override {
    (void)request;
    Status auth = Authorize(context);
    if (!auth.ok()) return auth;

    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& [isbn, book] : books_) {
      if (!writer->Write(book)) {
        // 客户端中断，停止写出。
        return Status(grpc::StatusCode::CANCELLED, "客户端已中断");
      }
    }
    std::cout << "[server] 已列出 " << books_.size() << " 本书" << std::endl;
    return Status::OK;
  }

  /**
   * @brief 创建书。
   */
  Status CreateBook(ServerContext* context, const CreateBookRequest* request,
                    Book* reply) override {
    Status auth = Authorize(context);
    if (!auth.ok()) return auth;

    const Book& book = request->book();

    // 参数校验。
    if (book.isbn().empty() || book.title().empty()) {
      return Status(grpc::StatusCode::INVALID_ARGUMENT,
                    "isbn 与 title 不能为空");
    }

    std::lock_guard<std::mutex> lock(mutex_);
    if (books_.count(book.isbn()) > 0) {
      return Status(grpc::StatusCode::ALREADY_EXISTS,
                    "书籍已存在: " + book.isbn());
    }

    books_[book.isbn()] = book;
    *reply = book;
    std::cout << "[server] 创建书籍: " << book.title() << std::endl;
    return Status::OK;
  }

  /**
   * @brief 删除书。
   */
  Status DeleteBook(ServerContext* context, const DeleteBookRequest* request,
                    DeleteBookResponse* reply) override {
    Status auth = Authorize(context);
    if (!auth.ok()) return auth;

    std::lock_guard<std::mutex> lock(mutex_);
    auto it = books_.find(request->isbn());
    if (it == books_.end()) {
      return Status(grpc::StatusCode::NOT_FOUND,
                    "书籍不存在: " + request->isbn());
    }

    books_.erase(it);
    reply->set_success(true);
    std::cout << "[server] 删除书籍: " << request->isbn() << std::endl;
    return Status::OK;
  }

  /**
   * @brief 批量创建书（客户端流式）。
   */
  Status BatchCreateBooks(ServerContext* context,
                          ServerReader<CreateBookRequest>* reader,
                          BatchCreateResponse* reply) override {
    Status auth = Authorize(context);
    if (!auth.ok()) return auth;

    int created = 0;
    CreateBookRequest request;
    while (reader->Read(&request)) {
      const Book& book = request.book();
      std::lock_guard<std::mutex> lock(mutex_);
      // 已存在则跳过（幂等），否则创建。
      if (books_.count(book.isbn()) == 0 && !book.isbn().empty()) {
        books_[book.isbn()] = book;
        ++created;
      }
    }

    reply->set_created_count(created);
    std::cout << "[server] 批量创建 " << created << " 本书" << std::endl;
    return Status::OK;
  }

 private:
  /**
   * @brief 校验客户端元数据中的认证令牌。
   *
   * @param context 服务端上下文。
   * @return OK 表示认证通过；否则返回 UNAUTHENTICATED。
   */
  Status Authorize(ServerContext* context) {
    const auto& md = context->client_metadata();
    auto it = md.find("authorization");
    if (it == md.end()) {
      return Status(grpc::StatusCode::UNAUTHENTICATED, "缺少认证令牌");
    }
    std::string token(it->second.data(), it->second.size());
    if (token != kAuthToken) {
      return Status(grpc::StatusCode::UNAUTHENTICATED, "认证令牌无效");
    }
    return Status::OK;
  }

  std::map<std::string, Book> books_;  ///< ISBN -> 书籍
  std::mutex mutex_;                   ///< 保护 books_ 的互斥锁
};

}  // namespace

/**
 * @brief 程序入口。
 *
 * @return 0 表示正常退出。
 */
int main() {
  BookstoreServiceImpl service;
  ServerBuilder builder;
  builder.AddListeningPort("0.0.0.0:50051", grpc::InsecureServerCredentials());
  builder.RegisterService(&service);
  std::unique_ptr<Server> server(builder.BuildAndStart());
  std::cout << "[server] 书店服务监听 0.0.0.0:50051" << std::endl;
  server->Wait();
  return 0;
}
