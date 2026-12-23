# CMakeLists.txt —— 第 8 章：TLS 安全通信
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter08_tls LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf REQUIRED CONFIG)
find_package(gRPC REQUIRED CONFIG)

add_library(helloworld_proto OBJECT
  generated/helloworld.pb.cc
  generated/helloworld.grpc.pb.cc
)
target_include_directories(helloworld_proto PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/generated
)
target_link_libraries(helloworld_proto PUBLIC
  protobuf::libprotobuf
  gRPC::grpc++
)

# 把证书目录的绝对路径通过编译宏注入到源码中。
set(CERT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/certs")

add_executable(greeter_server server/greeter_server.cc)
target_link_libraries(greeter_server PRIVATE helloworld_proto)
target_compile_definitions(greeter_server PRIVATE CERT_DIR="${CERT_DIR}")

add_executable(greeter_client client/greeter_client.cc)
target_link_libraries(greeter_client PRIVATE helloworld_proto)
target_compile_definitions(greeter_client PRIVATE CERT_DIR="${CERT_DIR}")

add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating gRPC C++ sources from helloworld.proto"
  VERBATIM
)
