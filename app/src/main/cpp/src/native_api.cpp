#include "semaphore_native/native_api.hpp"
#include "semaphore_native/analysis.hpp"

#include <cstring>
#include <new>
#include <string>

extern "C" const char* semaphore_native_analyze(const unsigned char* data, std::size_t size) {
  if (data == nullptr && size != 0) return nullptr;
  std::string input(reinterpret_cast<const char*>(data), reinterpret_cast<const char*>(data) + size);
  std::string output = semaphore::native::analyze_bundle_text(input);
  char* result = new (std::nothrow) char[output.size() + 1];
  if (!result) return nullptr;
  std::memcpy(result, output.data(), output.size());
  result[output.size()] = '\0';
  return result;
}

extern "C" void semaphore_native_free(const char* text) {
  delete[] text;
}
