#include "semaphore_native/analysis.hpp"
#include "semaphore_native/parsers.hpp"
#include "semaphore_native/string_utils.hpp"

#include <algorithm>

namespace semaphore::native {

namespace {
void add_diag(AnalysisReport& report, SignalKind kind, Severity severity, std::string code,
              std::string message, std::string location, int delta) {
  Diagnostic diag;
  diag.kind = kind;
  diag.severity = severity;
  diag.code = std::move(code);
  diag.message = std::move(message);
  diag.location = std::move(location);
  diag.score_delta = delta;
  report.health_score += delta;
  if (delta < 0) report.risk_score += -delta;
  report.diagnostics.push_back(std::move(diag));
}

int clamp_score(int value) {
  return std::max(0, std::min(100, value));
}
}

AnalysisReport analyze_repository(const RepoRecord& repo, const PipelineConfig& pipeline) {
  AnalysisReport report;
  report.counters["stages"] = static_cast<int>(pipeline.stages.size());
  int steps = 0;
  int deploy_steps = 0;
  int test_steps = 0;
  int cache_steps = 0;
  for (const auto& stage : pipeline.stages) {
    steps += static_cast<int>(stage.steps.size());
    for (const auto& step : stage.steps) {
      if (contains_ci(step.command, "test") || contains_ci(step.name, "test")) ++test_steps;
      if (contains_ci(step.command, "deploy") || contains_ci(step.name, "deploy")) ++deploy_steps;
      if (contains_ci(step.command, "cache") || contains_ci(step.name, "cache")) ++cache_steps;
      if (step.timeout_seconds == 0) {
        add_diag(report, SignalKind::Pipeline, Severity::Low, "STEP_TIMEOUT_MISSING",
                 "pipeline step has no explicit timeout", step.name, -2);
      }
      if (step.allow_failure && contains_ci(step.name + step.command, "test")) {
        add_diag(report, SignalKind::Test, Severity::Medium, "TEST_ALLOW_FAILURE",
                 "test step can fail without failing the pipeline", step.name, -8);
      }
    }
  }
  report.counters["steps"] = steps;
  report.counters["test_steps"] = test_steps;
  report.counters["deploy_steps"] = deploy_steps;
  report.counters["cache_steps"] = cache_steps;
  if (repo.name.empty()) add_diag(report, SignalKind::Repository, Severity::Medium, "REPO_NAME_MISSING", "repository name is missing", "repo", -6);
  if (repo.archived) add_diag(report, SignalKind::Repository, Severity::High, "REPO_ARCHIVED", "archived repository should not be released", repo.name, -20);
  if (repo.fork) add_diag(report, SignalKind::Repository, Severity::Medium, "REPO_IS_FORK", "forked repository needs provenance review", repo.name, -10);
  if (pipeline.stages.empty()) add_diag(report, SignalKind::Pipeline, Severity::High, "PIPELINE_EMPTY", "no pipeline stages were parsed", "pipeline", -25);
  if (steps == 0) add_diag(report, SignalKind::Pipeline, Severity::High, "PIPELINE_NO_STEPS", "pipeline has no executable steps", "pipeline", -20);
  if (test_steps == 0) add_diag(report, SignalKind::Test, Severity::Medium, "NO_TEST_STEP", "pipeline does not expose a clear test step", "pipeline", -12);
  if (deploy_steps > 0 && test_steps == 0) add_diag(report, SignalKind::Release, Severity::High, "DEPLOY_WITHOUT_TESTS", "deploy path appears before a test gate", "pipeline", -18);
  if (!pipeline.has_cache && cache_steps == 0) add_diag(report, SignalKind::Performance, Severity::Low, "CACHE_ABSENT", "pipeline does not appear to use build caching", "pipeline", -3);
  if (repo.open_issues > 200) add_diag(report, SignalKind::Repository, Severity::Medium, "MANY_OPEN_ISSUES", "repository has many open issues", repo.name, -7);
  if (repo.workflow_count == 0 && pipeline.name.empty()) add_diag(report, SignalKind::Pipeline, Severity::Medium, "WORKFLOW_COUNT_ZERO", "repository metadata reports no workflows", repo.name, -8);
  report.health_score = clamp_score(report.health_score);
  report.risk_score = clamp_score(report.risk_score);
  if (report.diagnostics.empty()) report.recommendations.push_back("Pipeline and repository metadata look release-ready.");
  else report.recommendations.push_back("Review diagnostics and resolve high-severity release blockers first.");
  report.summary = "repository=" + repo.owner + "/" + repo.name + "; stages=" + std::to_string(report.counters["stages"]) + "; steps=" + std::to_string(report.counters["steps"]);
  return report;
}

AnalysisReport analyze_artifacts(const std::vector<ArtifactRecord>& artifacts) {
  AnalysisReport report;
  report.counters["artifacts"] = static_cast<int>(artifacts.size());
  std::uint64_t total = 0;
  int packages = 0;
  int logs = 0;
  for (const auto& artifact : artifacts) {
    total += artifact.size_bytes;
    if (artifact.kind == "android-package") ++packages;
    if (artifact.kind == "log") ++logs;
    if (artifact.path.empty()) add_diag(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_PATH_EMPTY", "artifact has no stable path", "artifact", -6);
    if (artifact.size_bytes == 0) add_diag(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_ZERO_SIZE", "artifact is zero bytes", artifact.path, -2);
    if (artifact.checksum.size() < 8) add_diag(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_CHECKSUM_WEAK", "artifact checksum is missing or too short", artifact.path, -5);
    if (contains_ci(artifact.path, "secret") || contains_ci(artifact.path, "keystore")) add_diag(report, SignalKind::Security, Severity::Critical, "SENSITIVE_ARTIFACT", "artifact name suggests sensitive material", artifact.path, -30);
  }
  report.counters["android_packages"] = packages;
  report.counters["logs"] = logs;
  report.counters["total_size_kb"] = static_cast<int>(total / 1024);
  if (artifacts.empty()) add_diag(report, SignalKind::Artifact, Severity::Medium, "NO_ARTIFACTS", "no artifact manifest entries were parsed", "manifest", -8);
  if (packages == 0) add_diag(report, SignalKind::Release, Severity::Medium, "NO_ANDROID_PACKAGE", "manifest does not include an APK/AAB artifact", "manifest", -10);
  report.health_score = clamp_score(report.health_score);
  report.risk_score = clamp_score(report.risk_score);
  report.summary = "artifacts=" + std::to_string(artifacts.size()) + "; package_count=" + std::to_string(packages);
  return report;
}

AnalysisReport analyze_tests(const std::vector<TestCaseRecord>& tests) {
  AnalysisReport report;
  int passed = 0;
  int failed = 0;
  int flaky = 0;
  std::uint64_t total_ms = 0;
  for (const auto& test : tests) {
    total_ms += test.duration_ms;
    switch (test.outcome) {
      case BuildOutcome::Passed: ++passed; break;
      case BuildOutcome::Failed: ++failed; break;
      case BuildOutcome::Flaky: ++flaky; break;
      default: break;
    }
    if (test.name.empty()) add_diag(report, SignalKind::Test, Severity::Low, "TEST_NAME_EMPTY", "test case has no name", test.suite, -1);
    if (test.duration_ms > 60000) add_diag(report, SignalKind::Performance, Severity::Medium, "TEST_SLOW", "test case is slower than one minute", test.suite + "." + test.name, -5);
    if (contains_ci(test.message, "OutOfMemory") || contains_ci(test.message, "StackOverflow")) add_diag(report, SignalKind::Test, Severity::High, "JVM_RESOURCE_FAILURE", "test message contains a resource exhaustion failure", test.name, -15);
  }
  report.counters["tests"] = static_cast<int>(tests.size());
  report.counters["passed"] = passed;
  report.counters["failed"] = failed;
  report.counters["flaky"] = flaky;
  report.counters["duration_ms"] = static_cast<int>(std::min<std::uint64_t>(total_ms, 2147483647u));
  if (tests.empty()) add_diag(report, SignalKind::Test, Severity::Medium, "NO_TEST_CASES", "no test cases were parsed", "tests", -8);
  if (failed > 0) add_diag(report, SignalKind::Test, Severity::High, "TESTS_FAILED", "test report contains failing tests", "tests", -25);
  if (flaky > 0) add_diag(report, SignalKind::Test, Severity::Medium, "TESTS_FLAKY", "test report contains flaky tests", "tests", -12);
  report.health_score = clamp_score(report.health_score);
  report.risk_score = clamp_score(report.risk_score);
  report.summary = "tests=" + std::to_string(tests.size()) + "; failed=" + std::to_string(failed) + "; flaky=" + std::to_string(flaky);
  return report;
}

AnalysisReport analyze_dependencies(const std::vector<DependencyRecord>& dependencies) {
  AnalysisReport report;
  std::set<std::string> seen;
  int snapshots = 0;
  int dynamic = 0;
  for (const auto& dep : dependencies) {
    std::string key = dep.group + ":" + dep.artifact;
    if (!seen.insert(key).second) add_diag(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_DUPLICATE", "dependency appears more than once", key, -5);
    if (contains_ci(dep.version, "snapshot")) { ++snapshots; add_diag(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_SNAPSHOT", "snapshot dependency is not release-stable", key, -8); }
    if (dep.version == "+" || contains_ci(dep.version, "latest")) { ++dynamic; add_diag(report, SignalKind::Dependency, Severity::High, "DEPENDENCY_DYNAMIC", "dynamic dependency version reduces reproducibility", key, -15); }
    if (dep.version.empty()) add_diag(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_VERSION_EMPTY", "dependency has no version", key, -6);
  }
  report.counters["dependencies"] = static_cast<int>(dependencies.size());
  report.counters["snapshot_dependencies"] = snapshots;
  report.counters["dynamic_dependencies"] = dynamic;
  if (dependencies.empty()) add_diag(report, SignalKind::Dependency, Severity::Low, "NO_DEPENDENCIES_PARSED", "dependency lock content was empty or unrecognized", "dependencies", -2);
  report.health_score = clamp_score(report.health_score);
  report.risk_score = clamp_score(report.risk_score);
  report.summary = "dependencies=" + std::to_string(dependencies.size()) + "; dynamic=" + std::to_string(dynamic);
  return report;
}

ReleaseGateResult evaluate_release_gate(const AnalysisReport& repo_report,
                                        const AnalysisReport& artifact_report,
                                        const AnalysisReport& test_report,
                                        const AnalysisReport& dependency_report) {
  ReleaseGateResult gate;
  gate.confidence = clamp_score((repo_report.health_score + artifact_report.health_score + test_report.health_score + dependency_report.health_score) / 4);
  auto consume = [&](const AnalysisReport& report) {
    for (const auto& diag : report.diagnostics) {
      if (diag.severity == Severity::Critical || diag.severity == Severity::High) gate.blockers.push_back(diag);
      else if (diag.severity == Severity::Medium) gate.warnings.push_back(diag);
    }
  };
  consume(repo_report);
  consume(artifact_report);
  consume(test_report);
  consume(dependency_report);
  gate.allowed = gate.blockers.empty() && gate.confidence >= 70;
  if (!gate.allowed) gate.required_actions.push_back("Resolve high-severity blockers before release.");
  if (gate.confidence < 70) gate.required_actions.push_back("Improve health score by addressing dependency, test, and artifact findings.");
  if (gate.warnings.size() > 5) gate.required_actions.push_back("Triage accumulated medium-severity warnings.");
  return gate;
}

std::string analyze_bundle_text(std::string_view input) {
  std::vector<std::string> sections = split(input, '\f');
  std::string repo_text = sections.size() > 0 ? sections[0] : std::string(input);
  std::string pipeline_text = sections.size() > 1 ? sections[1] : std::string(input);
  std::string artifact_text = sections.size() > 2 ? sections[2] : std::string(input);
  std::string test_text = sections.size() > 3 ? sections[3] : std::string(input);
  std::string dependency_text = sections.size() > 4 ? sections[4] : std::string(input);
  RepoRecord repo = parse_repo_record(repo_text);
  PipelineConfig pipeline = parse_pipeline_config(pipeline_text);
  auto artifacts = parse_artifact_manifest(artifact_text);
  auto tests = parse_test_report(test_text);
  auto deps = parse_dependency_lock(dependency_text);
  AnalysisReport rr = analyze_repository(repo, pipeline);
  AnalysisReport ar = analyze_artifacts(artifacts);
  AnalysisReport tr = analyze_tests(tests);
  AnalysisReport dr = analyze_dependencies(deps);
  ReleaseGateResult gate = evaluate_release_gate(rr, ar, tr, dr);
  return render_analysis_report(rr) + "\n" + render_analysis_report(ar) + "\n" + render_analysis_report(tr) + "\n" + render_analysis_report(dr) + "\n" + render_release_gate(gate);
}

}  // namespace semaphore::native
