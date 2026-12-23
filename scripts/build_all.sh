#!/usr/bin/env bash
#
# 一键构建本仓库所有可编译的章节。
#
# @author 陈维桐 <qinkili@126.com>
#
set -euo pipefail

# 定位脚本所在目录（即仓库根目录的上一级）
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "${SCRIPT_DIR}")"

# 各可编译单元（名称 -> 相对仓库根的 CMake 工程目录）。
# 注意：第 1、3 章的构建入口在其子目录中。
declare -A UNITS=(
  ["第1章-序列化"]="chapter01-protobuf/1.4-serialization"
  ["第2章-HelloWorld"]="chapter02-helloworld"
  ["第3章-核心概念"]="chapter03-core-concepts/demo"
  ["第4章-四种RPC"]="chapter04-rpc-patterns"
  ["第5章-错误处理"]="chapter05-errors"
  ["第6章-元数据截止取消"]="chapter06-metadata-deadline"
  ["第7章-拦截器"]="chapter07-interceptors"
  ["第8章-TLS"]="chapter08-tls"
  ["第9章-异步API"]="chapter09-async"
  ["第10章-实战项目"]="chapter10-project"
)

BUILD_TYPE="${BUILD_TYPE:-Release}"
JOBS="${JOBS:-$(nproc)}"

echo "==> 构建根目录: ${ROOT_DIR}"
echo "==> 构建类型:   ${BUILD_TYPE}"
echo "==> 并行任务数: ${JOBS}"
echo

for name in "${!UNITS[@]}"; do
  dir="${ROOT_DIR}/${UNITS[$name]}"
  if [[ ! -f "${dir}/CMakeLists.txt" ]]; then
    echo "!! 跳过 ${name}: 未找到 ${dir}/CMakeLists.txt"
    continue
  fi
  echo "====> 构建 ${name} (${UNITS[$name]}) ===="
  cmake -S "${dir}" -B "${dir}/build" -DCMAKE_BUILD_TYPE="${BUILD_TYPE}"
  cmake --build "${dir}/build" -j "${JOBS}"
  echo
done

echo "==> 全部章节构建完成 ✅"
