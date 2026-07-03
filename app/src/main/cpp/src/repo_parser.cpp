#include "semaphore_native/parsers.hpp"
#include "semaphore_native/string_utils.hpp"

namespace semaphore::native {

RepoRecord parse_repo_record(std::string_view text) {
  RepoRecord repo;
  auto values = parse_key_value_lines(text);
  auto get = [&](const std::string& key) -> std::string {
    auto it = values.find(key);
    return it == values.end() ? std::string() : it->second;
  };
  repo.owner = get("owner");
  repo.name = get("name");
  repo.branch = get("branch");
  repo.language = get("language");
  repo.description = get("description");
  repo.visibility = visibility_from_text(get("visibility"));
  repo.stars = static_cast<int>(parse_int64(get("stars")).value_or(0));
  repo.forks = static_cast<int>(parse_int64(get("forks")).value_or(0));
  repo.open_issues = static_cast<int>(parse_int64(get("open_issues")).value_or(0));
  repo.workflow_count = static_cast<int>(parse_int64(get("workflow_count")).value_or(0));
  repo.archived = lower(get("archived")) == "true" || get("archived") == "1";
  repo.fork = lower(get("fork")) == "true" || get("fork") == "1";
  for (const auto& item : values) {
    if (starts_with(item.first, "label.")) {
      repo.labels[item.first.substr(6)] = item.second;
    }
  }
  if (repo.name.empty()) {
    for (const auto& line : split_lines(text)) {
      auto words = tokenize_words(line);
      if (!words.empty() && repo.name.empty()) repo.name = words.front();
      if (words.size() > 1 && repo.language.empty()) repo.language = words.back();
    }
  }
  return repo;
}

}  // namespace semaphore::native
