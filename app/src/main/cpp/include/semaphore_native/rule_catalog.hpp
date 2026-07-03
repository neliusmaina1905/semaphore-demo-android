#pragma once
#include <string>
#include <vector>

namespace semaphore::native {

struct RuleSpec {
  const char* domain;
  const char* code;
  const char* field;
  const char* relation;
  const char* expected;
  const char* severity;
  int score_delta;
};

std::vector<RuleSpec> repository_rule_catalog();
std::vector<RuleSpec> pipeline_rule_catalog();
std::vector<RuleSpec> artifact_rule_catalog();
std::vector<RuleSpec> test_rule_catalog();
std::vector<RuleSpec> dependency_rule_catalog();
std::vector<RuleSpec> combined_rule_catalog();

}  // namespace semaphore::native
