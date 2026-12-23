# CMakeLists.txt —— 第 4 章：四种 RPC 通信模式
#
# 构建方法:
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
#   cmake --build build -j
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter04_rpc_patterns LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf REQUIRED CONFIG)
find_package(gRPC REQUIRED CONFIG)

add_library(calculator_proto OBJECT
  generated/calculator.pb.cc
  generated/calculator.grpc.pb.cc
)
target_include_directories(calculator_proto PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/generated
)
target_link_libraries(calculator_proto PUBLIC
  protobuf::libprotobuf
  gRPC::grpc++
)

add_executable(calculator_server server/calculator_server.cc)
target_link_libraries(calculator_server PRIVATE calculator_proto)

# 客户端使用了 std::thread，需要链接线程库。
add_executable(calculator_client client/calculator_client.cc)
target_link_libraries(calculator_client PRIVATE calculator_proto)

add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating gRPC C++ sources from calculator.proto"
  VERBATIM
)
