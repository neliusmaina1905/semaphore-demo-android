#pragma once
#include "semaphore_native/model.hpp"
#include "semaphore_native/parsers.hpp"
#include <map>
#include <string>
#include <vector>

namespace semaphore::native {

class RepositoryIndex {
 public:
  void add(RepoRecord repo);
  std::vector<RepoRecord> search(const QueryExpression& query) const;
  std::vector<RepoRecord> by_language(const std::string& language) const;
  std::vector<RepoRecord> top_by_stars(std::size_t limit) const;
  std::string summarize() const;
  std::size_t size() const { return repos_.size(); }
 private:
  std::vector<RepoRecord> repos_;
  std::map<std::string, std::vector<std::size_t>> by_language_;
  std::map<std::string, std::size_t> by_full_name_;
};

std::vector<std::string> diff_pipeline_configs(const PipelineConfig& before, const PipelineConfig& after);
std::vector<std::string> recommend_actions(const AnalysisReport& report);

}  // namespace semaphore::native
