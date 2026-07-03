#include <cstddef>
#include <cstdint>
#include <string>
#include "semaphore_native/analysis.hpp"
#include "semaphore_native/parsers.hpp"
#include "semaphore_native/repository_index.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (data == nullptr && size != 0) return 0;
  std::string input(reinterpret_cast<const char*>(data), size);
  (void)semaphore::native::analyze_bundle_text(input);
  return 0;
}
