#pragma once

#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace semaphore::native {

enum class Severity {
  Info,
  Low,
  Medium,
  High,
  Critical
};

enum class BuildOutcome {
  Unknown,
  Passed,
  Failed,
  Flaky,
  Cancelled,
  TimedOut
};

enum class Visibility {
  Unknown,
  Public,
  Private,
  Internal
};

enum class SignalKind {
  Repository,
  Pipeline,
  Artifact,
  Test,
  Dependency,
  Release,
  Query,
  Storage,
  Security,
  Performance
};

struct Diagnostic {
  SignalKind kind = SignalKind::Repository;
  Severity severity = Severity::Info;
  std::string code;
  std::string message;
  std::string location;
  int score_delta = 0;
};

struct RepoRecord {
  std::string owner;
  std::string name;
  std::string branch;
  std::string language;
  std::string description;
  Visibility visibility = Visibility::Unknown;
  int stars = 0;
  int forks = 0;
  int open_issues = 0;
  int workflow_count = 0;
  bool archived = false;
  bool fork = false;
  std::map<std::string, std::string> labels;
};

struct BuildStep {
  std::string name;
  std::string command;
  std::vector<std::string> dependencies;
  std::map<std::string, std::string> environment;
  int timeout_seconds = 0;
  bool allow_failure = false;
};

struct PipelineStage {
  std::string name;
  std::vector<BuildStep> steps;
  std::vector<std::string> artifacts;
  std::vector<std::string> secrets;
  std::map<std::string, std::string> metadata;
};

struct PipelineConfig {
  std::string name;
  std::string agent_machine;
  std::vector<PipelineStage> stages;
  std::map<std::string, std::string> global_env;
  bool has_cache = false;
  bool has_deploy = false;
};

struct ArtifactRecord {
  std::string path;
  std::string kind;
  std::string checksum;
  std::string content_type;
  std::uint64_t size_bytes = 0;
  std::map<std::string, std::string> attributes;
};

struct TestCaseRecord {
  std::string suite;
  std::string name;
  BuildOutcome outcome = BuildOutcome::Unknown;
  std::uint64_t duration_ms = 0;
  std::string message;
  std::vector<std::string> tags;
};

struct DependencyRecord {
  std::string group;
  std::string artifact;
  std::string version;
  std::string scope;
  std::vector<std::string> requested_by;
};

struct QueryToken {
  std::string key;
  std::string op;
  std::string value;
  bool negated = false;
};

struct QueryExpression {
  std::vector<QueryToken> tokens;
  std::string free_text;
  bool require_all = true;
};

struct AnalysisReport {
  int health_score = 100;
  int risk_score = 0;
  std::vector<Diagnostic> diagnostics;
  std::vector<std::string> recommendations;
  std::map<std::string, int> counters;
  std::string summary;
};

struct ReleaseGateResult {
  bool allowed = true;
  int confidence = 100;
  std::vector<Diagnostic> blockers;
  std::vector<Diagnostic> warnings;
  std::vector<std::string> required_actions;
};

std::string to_string(Severity severity);
std::string to_string(BuildOutcome outcome);
std::string to_string(SignalKind kind);
Severity severity_from_text(const std::string& text);
BuildOutcome outcome_from_text(const std::string& text);
Visibility visibility_from_text(const std::string& text);

}  // namespace semaphore::native
