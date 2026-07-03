#!/bin/bash -eu

SRC_DIR="${SRC:-$(pwd)}"
OUT_DIR="${OUT:-$SRC_DIR/out}"
CXX_BIN="${CXX:-clang++}"
mkdir -p "$OUT_DIR" "$OUT_DIR/obj"

INCLUDE_FLAGS="-I$SRC_DIR/app/src/main/cpp/include"
COMMON_FLAGS="${CXXFLAGS:-} -std=c++17 -O1 -g -fno-omit-frame-pointer -Wall -Wextra $INCLUDE_FLAGS"
ENGINE="${LIB_FUZZING_ENGINE:-}"

CORE_SOURCES=(
  "$SRC_DIR/app/src/main/cpp/src/model.cpp"
  "$SRC_DIR/app/src/main/cpp/src/string_utils.cpp"
  "$SRC_DIR/app/src/main/cpp/src/repo_parser.cpp"
  "$SRC_DIR/app/src/main/cpp/src/pipeline_parser.cpp"
  "$SRC_DIR/app/src/main/cpp/src/artifact_manifest.cpp"
  "$SRC_DIR/app/src/main/cpp/src/test_report_parser.cpp"
  "$SRC_DIR/app/src/main/cpp/src/dependency_parser.cpp"
  "$SRC_DIR/app/src/main/cpp/src/query_engine.cpp"
  "$SRC_DIR/app/src/main/cpp/src/analysis_engine.cpp"
  "$SRC_DIR/app/src/main/cpp/src/report_writer.cpp"
  "$SRC_DIR/app/src/main/cpp/src/repository_index.cpp"
  "$SRC_DIR/app/src/main/cpp/src/native_api.cpp"
 )

OBJECTS=""
for source in "${CORE_SOURCES[@]}"; do
  object="$OUT_DIR/obj/$(basename "$source" .cpp).o"
  "$CXX_BIN" $COMMON_FLAGS -c "$source" -o "$object"
  OBJECTS="$OBJECTS $object"
done

build_fuzzer() {
  local harness="$1"
  local name
  name="$(basename "$harness" .cc)"
  "$CXX_BIN" $COMMON_FLAGS "$harness" $OBJECTS $ENGINE -o "$OUT_DIR/$name"
}

build_fuzzer "$SRC_DIR/fuzz/pipeline_parser_fuzzer.cc"
build_fuzzer "$SRC_DIR/fuzz/artifact_manifest_fuzzer.cc"
build_fuzzer "$SRC_DIR/fuzz/test_report_fuzzer.cc"
build_fuzzer "$SRC_DIR/fuzz/query_engine_fuzzer.cc"
build_fuzzer "$SRC_DIR/fuzz/release_gate_fuzzer.cc"
