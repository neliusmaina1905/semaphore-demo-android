#include <cstddef>
#include <cstdint>
#include <string>
#include "semaphore_native/analysis.hpp"
#include "semaphore_native/parsers.hpp"
#include "semaphore_native/repository_index.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (data == nullptr && size != 0) return 0;
  std::string input(reinterpret_cast<const char*>(data), size);
  auto query = semaphore::native::parse_query_expression(input);
  semaphore::native::RepositoryIndex index;
  index.add(semaphore::native::parse_repo_record("owner=semaphore\nname=android-demo\nlanguage=kotlin\nstars=10"));
  index.add(semaphore::native::parse_repo_record(input));
  auto matches = index.search(query);
  (void)matches;
  (void)semaphore::native::explain_query(query);
  return 0;
}
