# CMakeLists.txt —— 第 10 章：综合实战项目（书店）
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter10_bookstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf REQUIRED CONFIG)
find_package(gRPC REQUIRED CONFIG)

add_library(bookstore_proto OBJECT
  generated/bookstore.pb.cc
  generated/bookstore.grpc.pb.cc
)
target_include_directories(bookstore_proto PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/generated
)
target_link_libraries(bookstore_proto PUBLIC
  protobuf::libprotobuf
  gRPC::grpc++
)

add_executable(bookstore_server server/bookstore_server.cc)
target_link_libraries(bookstore_server PRIVATE bookstore_proto)

add_executable(bookstore_client client/bookstore_client.cc)
target_link_libraries(bookstore_client PRIVATE bookstore_proto)

add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating gRPC C++ sources from bookstore.proto"
  VERBATIM
)
