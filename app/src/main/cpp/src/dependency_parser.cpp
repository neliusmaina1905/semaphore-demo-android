#include "semaphore_native/parsers.hpp"
#include "semaphore_native/string_utils.hpp"

namespace semaphore::native {

std::vector<DependencyRecord> parse_dependency_lock(std::string_view text) {
  std::vector<DependencyRecord> dependencies;
  for (std::string raw : split_lines(text)) {
    std::string line = trim(raw);
    if (line.empty() || starts_with(line, "#")) continue;
    std::replace(line.begin(), line.end(), ';', ':');
    std::vector<std::string> parts = split(line, ':');
    if (parts.size() >= 3) {
      DependencyRecord dep;
      dep.group = trim(parts[0]);
      dep.artifact = trim(parts[1]);
      dep.version = trim(parts[2]);
      dep.scope = parts.size() >= 4 ? trim(parts[3]) : "implementation";
      if (!dep.group.empty() && !dep.artifact.empty()) dependencies.push_back(dep);
    } else {
      auto kv = parse_key_value_lines(line);
      if (!kv.empty()) {
        DependencyRecord dep;
        dep.group = kv["group"];
        dep.artifact = kv["artifact"];
        dep.version = kv["version"];
        dep.scope = kv.count("scope") ? kv["scope"] : "implementation";
        if (!dep.artifact.empty()) dependencies.push_back(dep);
      }
    }
  }
  return dependencies;
}

}  // namespace semaphore::native
