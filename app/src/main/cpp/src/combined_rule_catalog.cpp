#include "semaphore_native/rule_catalog.hpp"

namespace semaphore::native {

std::vector<RuleSpec> combined_rule_catalog() {
  std::vector<RuleSpec> combined;
  auto append = [&](std::vector<RuleSpec> rules) {
    combined.insert(combined.end(), rules.begin(), rules.end());
  };
  append(repository_rule_catalog());
  append(pipeline_rule_catalog());
  append(artifact_rule_catalog());
  append(test_rule_catalog());
  append(dependency_rule_catalog());
  return combined;
}

}  // namespace semaphore::native
