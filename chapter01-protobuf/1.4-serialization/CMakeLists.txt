# CMakeLists.txt —— 第 1.4 节：protobuf 序列化/反序列化示例
#
# 本工程演示：只用 protobuf（不涉及 gRPC）完成消息的序列化与反序列化。
# 生成的 person.pb.h / person.pb.cc 已提交到 generated/ 目录，直接编译即可。
#
# 构建方法:
#   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
#   cmake --build build -j
#   ./build/serialization_demo
#
# @author 陈维桐 <qinkili@126.com>

cmake_minimum_required(VERSION 3.16)
project(chapter01_serialization LANGUAGES CXX)

# ---- 语言标准 ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- 查找 protobuf ----
# 使用 CONFIG 模式，避免找到系统旧版 protobuf。
# 若安装在 miniconda，需先导出:
#   export CMAKE_PREFIX_PATH="$HOME/miniconda3:$CMAKE_PREFIX_PATH"
find_package(Protobuf REQUIRED CONFIG)

# ---- 可执行目标 ----
# 直接编译已生成的 person.pb.cc + 我们的 main.cc。
add_executable(serialization_demo
  src/main.cc
  generated/person.pb.cc
)

# 头文件搜索路径：让 #include "person.pb.h" 能被找到。
target_include_directories(serialization_demo PRIVATE
  generated
  ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接 protobuf 运行时库。
target_link_libraries(serialization_demo PRIVATE protobuf::libprotobuf)

# ---- 可选：重新生成 proto 代码 ----
# 需在 PATH 或 $PROTOC 中能找到 protoc:
#   make regen  或  ./regen.sh
add_custom_target(regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/regen.sh"
  COMMENT "Regenerating protobuf C++ sources from person.proto"
  VERBATIM
)
