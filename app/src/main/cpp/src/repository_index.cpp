#include "semaphore_native/repository_index.hpp"
#include "semaphore_native/analysis.hpp"
#include "semaphore_native/string_utils.hpp"

#include <algorithm>

namespace semaphore::native {

void RepositoryIndex::add(RepoRecord repo) {
  std::string full = lower(repo.owner + "/" + repo.name);
  auto it = by_full_name_.find(full);
  if (it != by_full_name_.end()) {
    repos_[it->second] = std::move(repo);
    return;
  }
  std::size_t pos = repos_.size();
  by_full_name_[full] = pos;
  by_language_[lower(repo.language)].push_back(pos);
  repos_.push_back(std::move(repo));
}

std::vector<RepoRecord> RepositoryIndex::search(const QueryExpression& query) const {
  return filter_repositories(repos_, query);
}

std::vector<RepoRecord> RepositoryIndex::by_language(const std::string& language) const {
  std::vector<RepoRecord> result;
  auto it = by_language_.find(lower(language));
  if (it == by_language_.end()) return result;
  for (std::size_t index : it->second) {
    if (index < repos_.size()) result.push_back(repos_[index]);
  }
  return result;
}

std::vector<RepoRecord> RepositoryIndex::top_by_stars(std::size_t limit) const {
  std::vector<RepoRecord> result = repos_;
  std::sort(result.begin(), result.end(), [](const RepoRecord& a, const RepoRecord& b) {
    if (a.stars != b.stars) return a.stars > b.stars;
    if (a.forks != b.forks) return a.forks > b.forks;
    return a.name < b.name;
  });
  if (result.size() > limit) result.resize(limit);
  return result;
}

std::string RepositoryIndex::summarize() const {
  std::ostringstream out;
  out << "repositories=" << repos_.size();
  for (const auto& group : by_language_) {
    if (!group.first.empty()) out << "; " << group.first << "=" << group.second.size();
  }
  return out.str();
}

std::vector<std::string> diff_pipeline_configs(const PipelineConfig& before, const PipelineConfig& after) {
  std::vector<std::string> changes;
  if (before.name != after.name) changes.push_back("pipeline name changed");
  if (before.agent_machine != after.agent_machine) changes.push_back("agent machine changed");
  if (before.stages.size() != after.stages.size()) changes.push_back("stage count changed");
  std::size_t count = std::min(before.stages.size(), after.stages.size());
  for (std::size_t i = 0; i < count; ++i) {
    const auto& a = before.stages[i];
    const auto& b = after.stages[i];
    if (a.name != b.name) changes.push_back("stage " + std::to_string(i) + " renamed");
    if (a.steps.size() != b.steps.size()) changes.push_back("stage " + a.name + " step count changed");
    std::size_t step_count = std::min(a.steps.size(), b.steps.size());
    for (std::size_t j = 0; j < step_count; ++j) {
      if (a.steps[j].command != b.steps[j].command) changes.push_back("command changed in stage " + a.name + " step " + std::to_string(j));
      if (a.steps[j].timeout_seconds != b.steps[j].timeout_seconds) changes.push_back("timeout changed in stage " + a.name + " step " + std::to_string(j));
    }
  }
  return changes;
}

std::vector<std::string> recommend_actions(const AnalysisReport& report) {
  std::vector<std::string> actions;
  for (const auto& d : report.diagnostics) {
    if (d.code.find("TEST") != std::string::npos) actions.push_back("stabilize tests: " + d.location);
    else if (d.code.find("DEPENDENCY") != std::string::npos) actions.push_back("pin dependency metadata: " + d.location);
    else if (d.code.find("ARTIFACT") != std::string::npos) actions.push_back("review artifact: " + d.location);
    else if (d.severity == Severity::Critical || d.severity == Severity::High) actions.push_back("resolve high severity signal: " + d.code);
  }
  std::sort(actions.begin(), actions.end());
  actions.erase(std::unique(actions.begin(), actions.end()), actions.end());
  if (actions.empty()) actions.push_back("no immediate action required");
  return actions;
}

}  // namespace semaphore::native
