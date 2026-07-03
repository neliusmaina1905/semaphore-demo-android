# Native C++ fuzzing layer

This project includes a native C++ analysis subsystem under `app/src/main/cpp`. It is connected to the Android app through `NativeAnalysisBridge` and is fuzzed directly through libFuzzer harnesses in `fuzz/`.

## Native responsibilities

The native layer models CI and repository data that already exists in the app domain:

- repository metadata parsing
- Semaphore-style pipeline parsing
- artifact manifest parsing
- unit-test report parsing
- dependency lock parsing
- query/filter evaluation
- release gate scoring
- JSON report rendering

## Fuzz targets

- `pipeline_parser_fuzzer`: parses CI pipeline text and runs repository health analysis.
- `artifact_manifest_fuzzer`: parses artifact manifests and scores artifact risk.
- `test_report_fuzzer`: parses XML/text test results and scores failure/flakiness risk.
- `query_engine_fuzzer`: parses repository search filters and evaluates them against an index.
- `release_gate_fuzzer`: exercises the combined bundle parser and release-gate evaluator.

## Local native smoke build

From the repo root on Linux/WSL with clang installed:

```bash
mkdir -p /tmp/semaphore-fuzz-out
export OUT=/tmp/semaphore-fuzz-out
export LIB_FUZZING_ENGINE="-fsanitize=fuzzer,address,undefined"
export CXXFLAGS="-fsanitize=address,undefined"
.clusterfuzzlite/build.sh
/tmp/semaphore-fuzz-out/pipeline_parser_fuzzer fuzz/corpus/pipeline_parser_fuzzer -runs=1000
```

## Android sync notes

The Android app uses CMake at `app/src/main/cpp/CMakeLists.txt`. Android Studio may ask to install CMake and the NDK if they are not already present.

## Crash-hunting guidance

Start fuzzing with the provided per-harness corpora. Useful sanitizer findings would be native crashes that occur inside the parser, index, scoring, or report-rendering code. Harness-only failures or environment failures are not useful submission crashes.
