# CMakeLists.txt —— 第 2 章：Hello World（第一个 gRPC 服务）
#
# 本工程演示一个最小 gRPC 服务的完整构建：
#   proto 定义 -> 生成代码(generated/) -> 服务端/客户端 -> 链接 gRPC 库
#
# 构建方法:
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
#   cmake --build build -j
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter02_helloworld LANGUAGES CXX)

# ---- 语言标准 ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- 查找 protobuf 与 gRPC ----
# 使用 CONFIG 模式，避免误用系统旧版。
# 若安装在 miniconda，需先导出:
#   export CMAKE_PREFIX_PATH="$HOME/miniconda3:$CMAKE_PREFIX_PATH"
find_package(Protobuf REQUIRED CONFIG)
find_package(gRPC REQUIRED CONFIG)

# ---- 公共依赖库：已生成的 protobuf / gRPC 代码 ----
# 服务端与客户端都需要链接生成代码，故抽成一个 OBJECT 库复用。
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

# ---- 服务端可执行文件 ----
add_executable(greeter_server server/greeter_server.cc)
target_link_libraries(greeter_server PRIVATE helloworld_proto)

# ---- 客户端可执行文件 ----
add_executable(greeter_client client/greeter_client.cc)
target_link_libraries(greeter_client PRIVATE helloworld_proto)

# ---- 可选：重新生成 proto 代码 ----
# 需要能找到 protoc 与 grpc_cpp_plugin：
#   make regen  或  ./regen.sh
add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating gRPC C++ sources from helloworld.proto"
  VERBATIM
)
