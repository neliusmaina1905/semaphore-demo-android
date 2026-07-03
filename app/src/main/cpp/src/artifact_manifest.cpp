#include "semaphore_native/parsers.hpp"
#include "semaphore_native/string_utils.hpp"

namespace semaphore::native {

namespace {
std::string infer_kind(const std::string& path, const std::string& type) {
  std::string p = lower(path);
  std::string t = lower(type);
  if (contains_ci(t, "apk") || ends_with(p, ".apk")) return "android-package";
  if (contains_ci(t, "zip") || ends_with(p, ".zip")) return "archive";
  if (ends_with(p, ".json")) return "metadata";
  if (ends_with(p, ".xml")) return "report";
  if (ends_with(p, ".txt") || ends_with(p, ".log")) return "log";
  if (contains_ci(path, "coverage")) return "coverage";
  return "generic";
}
}

std::vector<ArtifactRecord> parse_artifact_manifest(std::string_view text) {
  std::vector<ArtifactRecord> artifacts;
  ArtifactRecord current;
  bool active = false;
  auto flush = [&]() {
    if (!active) return;
    if (current.path.empty()) current.path = "artifact-" + std::to_string(artifacts.size());
    current.path = normalize_path(current.path);
    current.kind = current.kind.empty() ? infer_kind(current.path, current.content_type) : current.kind;
    if (current.checksum.empty()) current.checksum = stable_hash_hex(current.path + std::to_string(current.size_bytes));
    artifacts.push_back(current);
    current = ArtifactRecord{};
    active = false;
  };

  for (std::string raw : split_lines(text)) {
    std::string line = trim(raw);
    if (line.empty() || starts_with(line, "#")) continue;
    if (starts_with(line, "- ")) {
      flush();
      active = true;
      line = trim(line.substr(2));
      if (!line.empty() && line.find(':') == std::string::npos) current.path = line;
    }
    auto pos = line.find(':');
    if (pos == std::string::npos) pos = line.find('=');
    if (pos == std::string::npos) {
      if (!active) active = true;
      if (current.path.empty()) current.path = line;
      continue;
    }
    if (!active) active = true;
    std::string key = lower(trim(line.substr(0, pos)));
    std::string value = trim(line.substr(pos + 1));
    if (key == "path" || key == "file" || key == "name") current.path = value;
    else if (key == "kind" || key == "type") current.kind = value;
    else if (key == "checksum" || key == "sha256" || key == "hash") current.checksum = value;
    else if (key == "content_type" || key == "mime") current.content_type = value;
    else if (key == "size" || key == "size_bytes" || key == "bytes") current.size_bytes = static_cast<std::uint64_t>(std::max<std::int64_t>(0, parse_int64(value).value_or(0)));
    else current.attributes[key] = value;
  }
  flush();
  return artifacts;
}

}  // namespace semaphore::native
