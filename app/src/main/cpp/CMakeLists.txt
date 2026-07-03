cmake_minimum_required(VERSION 3.10.2)
project(semaphore_native LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SEMAPHORE_NATIVE_SOURCES
    src/model.cpp
    src/string_utils.cpp
    src/repo_parser.cpp
    src/pipeline_parser.cpp
    src/artifact_manifest.cpp
    src/test_report_parser.cpp
    src/dependency_parser.cpp
    src/query_engine.cpp
    src/analysis_engine.cpp
    src/report_writer.cpp
    src/repository_index.cpp
    src/native_api.cpp
 )

add_library(semaphore_native SHARED
    ${SEMAPHORE_NATIVE_SOURCES}
    jni/NativeAnalysisBridge.cpp
)

target_include_directories(semaphore_native PRIVATE include)

target_compile_options(semaphore_native PRIVATE
    -Wall
    -Wextra
    -Werror=return-type
)
