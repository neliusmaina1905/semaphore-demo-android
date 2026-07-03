#include <cstddef>
#include <cstdint>
#include <string>
#include "semaphore_native/analysis.hpp"
#include "semaphore_native/parsers.hpp"
#include "semaphore_native/repository_index.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (data == nullptr && size != 0) return 0;
  std::string input(reinterpret_cast<const char*>(data), size);
  auto pipeline = semaphore::native::parse_pipeline_config(input);
  auto repo = semaphore::native::parse_repo_record(input);
  auto report = semaphore::native::analyze_repository(repo, pipeline);
  (void)semaphore::native::render_analysis_report(report);
  return 0;
}
