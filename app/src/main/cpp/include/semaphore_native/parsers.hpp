#pragma once
#include "semaphore_native/model.hpp"
#include <string_view>

namespace semaphore::native {

RepoRecord parse_repo_record(std::string_view text);
PipelineConfig parse_pipeline_config(std::string_view text);
std::vector<ArtifactRecord> parse_artifact_manifest(std::string_view text);
std::vector<TestCaseRecord> parse_test_report(std::string_view text);
std::vector<DependencyRecord> parse_dependency_lock(std::string_view text);
QueryExpression parse_query_expression(std::string_view text);
std::string explain_query(const QueryExpression& expression);

}  // namespace semaphore::native
