#pragma once
#include "semaphore_native/model.hpp"
#include <string_view>

namespace semaphore::native {

AnalysisReport analyze_repository(const RepoRecord& repo, const PipelineConfig& pipeline);
AnalysisReport analyze_artifacts(const std::vector<ArtifactRecord>& artifacts);
AnalysisReport analyze_tests(const std::vector<TestCaseRecord>& tests);
AnalysisReport analyze_dependencies(const std::vector<DependencyRecord>& dependencies);
ReleaseGateResult evaluate_release_gate(const AnalysisReport& repo_report,
                                        const AnalysisReport& artifact_report,
                                        const AnalysisReport& test_report,
                                        const AnalysisReport& dependency_report);
std::string render_analysis_report(const AnalysisReport& report);
std::string render_release_gate(const ReleaseGateResult& gate);
std::string analyze_bundle_text(std::string_view input);
std::vector<RepoRecord> filter_repositories(const std::vector<RepoRecord>& repos,
                                            const QueryExpression& query);

}  // namespace semaphore::native
