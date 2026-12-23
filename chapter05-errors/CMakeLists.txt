# CMakeLists.txt —— 第 5 章：错误处理与状态码
#
# 构建方法:
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
#   cmake --build build -j
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter05_errors LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf REQUIRED CONFIG)
find_package(gRPC REQUIRED CONFIG)

add_library(error_demo_proto OBJECT
  generated/error_demo.pb.cc
  generated/error_demo.grpc.pb.cc
)
target_include_directories(error_demo_proto PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/generated
)
target_link_libraries(error_demo_proto PUBLIC
  protobuf::libprotobuf
  gRPC::grpc++
)

add_executable(error_demo_server server/error_demo_server.cc)
target_link_libraries(error_demo_server PRIVATE error_demo_proto)

add_executable(error_demo_client client/error_demo_client.cc)
target_link_libraries(error_demo_client PRIVATE error_demo_proto)

add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating gRPC C++ sources from error_demo.proto"
  VERBATIM
)
