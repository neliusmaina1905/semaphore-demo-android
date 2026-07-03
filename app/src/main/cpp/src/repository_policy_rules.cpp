#include "semaphore_native/policy_rules.hpp"
#include "semaphore_native/string_utils.hpp"
#include <algorithm>
#include <set>

namespace semaphore::native {
namespace {
void push_rule(AnalysisReport& report, SignalKind kind, Severity severity, const std::string& code,
               const std::string& message, const std::string& location, int delta) {
  Diagnostic d;
  d.kind = kind;
  d.severity = severity;
  d.code = code;
  d.message = message;
  d.location = location;
  d.score_delta = delta;
  report.diagnostics.push_back(d);
  report.health_score = std::max(0, std::min(100, report.health_score + delta));
  if (delta < 0) report.risk_score = std::max(0, std::min(100, report.risk_score - delta));
}
}

void apply_repository_policy_rules(const RepoRecord& repo, AnalysisReport& report) {
  if (repo.name.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_IDENTITY_EMPTY", "repository identity is incomplete", "repo.name", -6);
  }
  if (repo.owner.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_OWNER_EMPTY", "repository owner is missing from metadata", "repo.owner", -4);
  }
  if (repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_BRANCH_EMPTY", "default branch is not described", "repo.branch", -3);
  }
  if (repo.language.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_LANGUAGE_EMPTY", "dominant language is not declared", "repo.language", -3);
  }
  if (repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::High, "REPO_ARCHIVED_RULE", "archived projects should not be released", "repo.archived", -20);
  }
  if (repo.fork) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_FORK_RULE", "fork metadata requires provenance review", "repo.fork", -10);
  }
  if (repo.open_issues > 50 && repo.stars < 5) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "ISSUE_PRESSURE_LOW_SIGNAL", "open issues are high compared with project signal", "repo.open_issues", -8);
  }
  if (repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "NO_WORKFLOW_METADATA", "repository workflow count is zero", "repo.workflow_count", -6);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_000", "stars suggests active project but workflow metadata is absent", "repo.stars", -3);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_001", "forks suggests active project but workflow metadata is absent", "repo.forks", -4);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_002", "open issue count crosses operational threshold 5", "repo.open_issues", -4);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_003", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_004", "stars suggests active project but workflow metadata is absent", "repo.stars", -7);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_005", "forks suggests active project but workflow metadata is absent", "repo.forks", -3);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_006", "open issue count crosses operational threshold 100", "repo.open_issues", -8);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_007", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_008", "stars suggests active project but workflow metadata is absent", "repo.stars", -6);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_009", "forks suggests active project but workflow metadata is absent", "repo.forks", -7);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_010", "open issue count crosses operational threshold 5", "repo.open_issues", -5);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_011", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_012", "stars suggests active project but workflow metadata is absent", "repo.stars", -5);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_013", "forks suggests active project but workflow metadata is absent", "repo.forks", -6);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_014", "open issue count crosses operational threshold 100", "repo.open_issues", -2);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_015", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_016", "stars suggests active project but workflow metadata is absent", "repo.stars", -4);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_017", "forks suggests active project but workflow metadata is absent", "repo.forks", -5);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_018", "open issue count crosses operational threshold 5", "repo.open_issues", -6);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_019", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_020", "stars suggests active project but workflow metadata is absent", "repo.stars", -3);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_021", "forks suggests active project but workflow metadata is absent", "repo.forks", -4);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_022", "open issue count crosses operational threshold 100", "repo.open_issues", -3);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_023", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_024", "stars suggests active project but workflow metadata is absent", "repo.stars", -7);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_025", "forks suggests active project but workflow metadata is absent", "repo.forks", -3);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_026", "open issue count crosses operational threshold 5", "repo.open_issues", -7);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_027", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_028", "stars suggests active project but workflow metadata is absent", "repo.stars", -6);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_029", "forks suggests active project but workflow metadata is absent", "repo.forks", -7);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_030", "open issue count crosses operational threshold 100", "repo.open_issues", -4);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_031", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_032", "stars suggests active project but workflow metadata is absent", "repo.stars", -5);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_033", "forks suggests active project but workflow metadata is absent", "repo.forks", -6);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_034", "open issue count crosses operational threshold 5", "repo.open_issues", -8);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_035", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_036", "stars suggests active project but workflow metadata is absent", "repo.stars", -4);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_037", "forks suggests active project but workflow metadata is absent", "repo.forks", -5);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_038", "open issue count crosses operational threshold 100", "repo.open_issues", -5);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_039", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_040", "stars suggests active project but workflow metadata is absent", "repo.stars", -3);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_041", "forks suggests active project but workflow metadata is absent", "repo.forks", -4);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_042", "open issue count crosses operational threshold 5", "repo.open_issues", -2);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_043", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_044", "stars suggests active project but workflow metadata is absent", "repo.stars", -7);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_045", "forks suggests active project but workflow metadata is absent", "repo.forks", -3);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_046", "open issue count crosses operational threshold 100", "repo.open_issues", -6);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_047", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_048", "stars suggests active project but workflow metadata is absent", "repo.stars", -6);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_049", "forks suggests active project but workflow metadata is absent", "repo.forks", -7);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_050", "open issue count crosses operational threshold 5", "repo.open_issues", -3);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_051", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_052", "stars suggests active project but workflow metadata is absent", "repo.stars", -5);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_053", "forks suggests active project but workflow metadata is absent", "repo.forks", -6);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_054", "open issue count crosses operational threshold 100", "repo.open_issues", -7);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_055", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_056", "stars suggests active project but workflow metadata is absent", "repo.stars", -4);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_057", "forks suggests active project but workflow metadata is absent", "repo.forks", -5);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_058", "open issue count crosses operational threshold 5", "repo.open_issues", -4);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_059", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_060", "stars suggests active project but workflow metadata is absent", "repo.stars", -3);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_061", "forks suggests active project but workflow metadata is absent", "repo.forks", -4);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_062", "open issue count crosses operational threshold 100", "repo.open_issues", -8);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_063", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_064", "stars suggests active project but workflow metadata is absent", "repo.stars", -7);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_065", "forks suggests active project but workflow metadata is absent", "repo.forks", -3);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_066", "open issue count crosses operational threshold 5", "repo.open_issues", -5);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_067", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_068", "stars suggests active project but workflow metadata is absent", "repo.stars", -6);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_069", "forks suggests active project but workflow metadata is absent", "repo.forks", -7);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_070", "open issue count crosses operational threshold 100", "repo.open_issues", -2);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_071", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 1 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_072", "stars suggests active project but workflow metadata is absent", "repo.stars", -5);
  }
  if (repo.forks >= 3 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_073", "forks suggests active project but workflow metadata is absent", "repo.forks", -6);
  }
  if (repo.open_issues >= 5 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_074", "open issue count crosses operational threshold 5", "repo.open_issues", -6);
  }
  if (repo.workflow_count >= 10 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_075", "workflow count crosses 10 while branch metadata is absent", "repo.workflow_count", -5);
  }
  if (repo.stars >= 20 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_076", "stars suggests active project but workflow metadata is absent", "repo.stars", -4);
  }
  if (repo.forks >= 50 && repo.workflow_count == 0) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_077", "forks suggests active project but workflow metadata is absent", "repo.forks", -5);
  }
  if (repo.open_issues >= 100 && !repo.archived) {
    push_rule(report, SignalKind::Repository, Severity::Medium, "REPO_POLICY_078", "open issue count crosses operational threshold 100", "repo.open_issues", -3);
  }
  if (repo.workflow_count >= 200 && repo.branch.empty()) {
    push_rule(report, SignalKind::Repository, Severity::Low, "REPO_POLICY_079", "workflow count crosses 200 while branch metadata is absent", "repo.workflow_count", -5);
  }
}
}  // namespace semaphore::native