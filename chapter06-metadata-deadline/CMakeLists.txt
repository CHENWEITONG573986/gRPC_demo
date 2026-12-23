# CMakeLists.txt —— 第 6 章：元数据 / 截止时间 / 取消
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter06_metadata_deadline LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf REQUIRED CONFIG)
find_package(gRPC REQUIRED CONFIG)
find_package(Threads REQUIRED)

add_library(echo_proto OBJECT
  generated/echo.pb.cc
  generated/echo.grpc.pb.cc
)
target_include_directories(echo_proto PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/generated
)
target_link_libraries(echo_proto PUBLIC
  protobuf::libprotobuf
  gRPC::grpc++
)

add_executable(echo_server server/echo_server.cc)
target_link_libraries(echo_server PRIVATE echo_proto Threads::Threads)

add_executable(echo_client client/echo_client.cc)
target_link_libraries(echo_client PRIVATE echo_proto Threads::Threads)

add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating gRPC C++ sources from echo.proto"
  VERBATIM
)
