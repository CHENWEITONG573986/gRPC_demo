#!/usr/bin/env bash
#
# 重新生成 person.proto 的 C++ 消息代码到 generated/ 目录。
#
# @author 陈维桐 <qinkili@126.com>
#
set -euo pipefail

PROTOC="${PROTOC:-$HOME/miniconda3/bin/protoc}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="${SCRIPT_DIR}/generated"

mkdir -p "${OUT_DIR}"

"${PROTOC}" \
  -I "${SCRIPT_DIR}/proto" \
  --cpp_out="${OUT_DIR}" \
  person.proto

echo "✅ 已重新生成到: ${OUT_DIR}"
