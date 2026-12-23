/**
 * @file bookstore_client.cc
 * @brief 第 10 章：综合实战项目——书店客户端。
 *
 * 按一个真实使用流程，依次演示：
 *   - 一元 RPC（GetBook / CreateBook / DeleteBook）；
 *   - 服务端流式（ListBooks）；
 *   - 客户端流式（BatchCreateBooks）；
 *   - 元数据认证（携带/缺失令牌）；
 *   - 错误处理（打印状态码与信息）。
 *
 * @author 陈维桐 <qinkili@126.com>
 * @date 2026-12-23
 */

#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "bookstore.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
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

/// 认证令牌（与服务端一致）。
constexpr char kAuthToken[] = "Bearer demo-token";

/**
 * @brief 向 ClientContext 添加认证令牌元数据。
 *
 * 注意：ClientContext 不可拷贝，故用指针参数原地配置。
 *
 * @param context 要配置的客户端上下文。
 */
void AddAuth(ClientContext* context) {
  context->AddMetadata("authorization", kAuthToken);
}

/**
 * @brief 打印调用结果。
 *
 * @param tag    场景标签。
 * @param status 调用状态。
 */
void PrintStatus(const std::string& tag, const Status& status) {
  if (status.ok()) {
    std::cout << "[" << tag << "] ✅ 成功" << std::endl;
  } else {
    std::cout << "[" << tag << "] ❌ 状态码=" << status.error_code()
              << " 信息=" << status.error_message() << std::endl;
  }
}

/**
 * @brief 演示一元查询 GetBook。
 */
void DemoGetBook(Bookstore::Stub* stub) {
  std::cout << "\n===== GetBook（一元） =====" << std::endl;

  // 存在的书
  {
    GetBookRequest request;
    request.set_isbn("978-1");
    Book reply;
    ClientContext context;
    AddAuth(&context);
    Status status = stub->GetBook(&context, request, &reply);
    if (status.ok()) {
      std::cout << "[查询 978-1] ✅ 《" << reply.title() << "》 "
                << reply.author() << " ¥" << reply.price() << std::endl;
    }
  }

  // 不存在的书
  {
    GetBookRequest request;
    request.set_isbn("999-9");
    Book reply;
    ClientContext context;
    AddAuth(&context);
    Status status = stub->GetBook(&context, request, &reply);
    PrintStatus("查询 999-9", status);
  }
}

/**
 * @brief 演示服务端流式 ListBooks。
 */
void DemoListBooks(Bookstore::Stub* stub) {
  std::cout << "\n===== ListBooks（服务端流式） =====" << std::endl;

  ListBooksRequest request;
  ClientContext context;
  AddAuth(&context);

  std::unique_ptr<grpc::ClientReader<Book>> reader =
      stub->ListBooks(&context, request);

  Book book;
  while (reader->Read(&book)) {
    std::cout << "  《" << book.title() << "》 " << book.author() << std::endl;
  }
  PrintStatus("ListBooks", reader->Finish());
}

/**
 * @brief 演示一元创建 CreateBook（含冲突与参数校验）。
 */
void DemoCreateBook(Bookstore::Stub* stub) {
  std::cout << "\n===== CreateBook（一元 + 错误处理） =====" << std::endl;

  // 正常创建
  {
    CreateBookRequest request;
    request.mutable_book()->set_isbn("978-3");
    request.mutable_book()->set_title("gRPC Up and Running");
    request.mutable_book()->set_author("Kasun");
    request.mutable_book()->set_price(79.0);
    Book reply;
    ClientContext context;
    AddAuth(&context);
    PrintStatus("创建 978-3", stub->CreateBook(&context, request, &reply));
  }

  // 重复创建
  {
    CreateBookRequest request;
    request.mutable_book()->set_isbn("978-1");
    request.mutable_book()->set_title("重复");
    Book reply;
    ClientContext context;
    AddAuth(&context);
    PrintStatus("重复创建 978-1", stub->CreateBook(&context, request, &reply));
  }

  // 参数非法（空 isbn）
  {
    CreateBookRequest request;
    request.mutable_book()->set_title("无 ISBN");
    Book reply;
    ClientContext context;
    AddAuth(&context);
    PrintStatus("创建空 ISBN", stub->CreateBook(&context, request, &reply));
  }
}

/**
 * @brief 演示客户端流式 BatchCreateBooks。
 */
void DemoBatchCreate(Bookstore::Stub* stub) {
  std::cout << "\n===== BatchCreateBooks（客户端流式） =====" << std::endl;

  BatchCreateResponse reply;
  ClientContext context;
  AddAuth(&context);
  std::unique_ptr<grpc::ClientWriter<CreateBookRequest>> writer =
      stub->BatchCreateBooks(&context, &reply);

  // 逐个发送三本书（其中一本与已有重复，会被跳过）。
  // 注意：protobuf 消息不支持花括号聚合初始化，需用 setter。
  struct BookInfo {
    const char* isbn;
    const char* title;
    const char* author;
    double price;
  };
  const BookInfo books[] = {
      {"978-4", "Design Patterns", "GoF", 120.0},
      {"978-5", "Clean Code", "Martin", 89.0},
      {"978-1", "重复书", "重复", 0.0},  // 已存在，将被跳过
  };
  for (const BookInfo& info : books) {
    CreateBookRequest request;
    Book* book = request.mutable_book();
    book->set_isbn(info.isbn);
    book->set_title(info.title);
    book->set_author(info.author);
    book->set_price(info.price);
    writer->Write(request);
    std::cout << "  发送: " << info.title << std::endl;
  }

  writer->WritesDone();
  Status status = writer->Finish();
  if (status.ok()) {
    std::cout << "[批量创建] ✅ 成功创建 " << reply.created_count()
              << " 本（跳过重复项）" << std::endl;
  } else {
    PrintStatus("批量创建", status);
  }
}

/**
 * @brief 演示一元删除 DeleteBook 与认证失败。
 */
void DemoDeleteAndAuth(Bookstore::Stub* stub) {
  std::cout << "\n===== DeleteBook + 认证 =====" << std::endl;

  // 正常删除
  {
    DeleteBookRequest request;
    request.set_isbn("978-3");
    DeleteBookResponse reply;
    ClientContext context;
    AddAuth(&context);
    PrintStatus("删除 978-3", stub->DeleteBook(&context, request, &reply));
  }

  // 认证失败：不带令牌
  {
    GetBookRequest request;
    request.set_isbn("978-1");
    Book reply;
    ClientContext context;  // 注意：未添加认证令牌
    Status status = stub->GetBook(&context, request, &reply);
    PrintStatus("无令牌查询", status);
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
  auto stub = Bookstore::NewStub(channel);

  DemoGetBook(stub.get());
  DemoListBooks(stub.get());
  DemoCreateBook(stub.get());
  DemoBatchCreate(stub.get());
  DemoDeleteAndAuth(stub.get());

  return 0;
}
