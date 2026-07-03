#pragma once
#include "semaphore_native/model.hpp"
#include <vector>

namespace semaphore::native {
void apply_repository_policy_rules(const RepoRecord& repo, AnalysisReport& report);
void apply_pipeline_policy_rules(const PipelineConfig& pipeline, AnalysisReport& report);
void apply_artifact_policy_rules(const std::vector<ArtifactRecord>& artifacts, AnalysisReport& report);
void apply_test_policy_rules(const std::vector<TestCaseRecord>& tests, AnalysisReport& report);
void apply_dependency_policy_rules(const std::vector<DependencyRecord>& deps, AnalysisReport& report);
}
