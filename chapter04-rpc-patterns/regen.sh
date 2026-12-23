#!/usr/bin/env bash
#
# 重新生成 calculator.proto 的 C++ 代码到 generated/ 目录。
#
# @author 陈维桐 <qinkili@126.com>
#
set -euo pipefail

PROTOC="${PROTOC:-$HOME/miniconda3/bin/protoc}"
GRPC_PLUGIN="${GRPC_PLUGIN:-$HOME/miniconda3/bin/grpc_cpp_plugin}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="${SCRIPT_DIR}/generated"

mkdir -p "${OUT_DIR}"

"${PROTOC}" \
  -I "${SCRIPT_DIR}/proto" \
  --cpp_out="${OUT_DIR}" \
  --grpc_out="${OUT_DIR}" \
  --plugin=protoc-gen-grpc="${GRPC_PLUGIN}" \
  calculator.proto

echo "✅ 已重新生成到: ${OUT_DIR}"
