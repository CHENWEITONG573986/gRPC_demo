# CMakeLists.txt —— 第 9 章：异步 API（CompletionQueue）
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter09_async LANGUAGES CXX)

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

add_executable(async_server server/async_server.cc)
target_link_libraries(async_server PRIVATE helloworld_proto)

add_executable(async_client client/async_client.cc)
target_link_libraries(async_client PRIVATE helloworld_proto)

add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating gRPC C++ sources from helloworld.proto"
  VERBATIM
)
