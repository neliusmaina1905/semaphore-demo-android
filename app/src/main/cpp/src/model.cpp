#include "semaphore_native/model.hpp"
#include "semaphore_native/string_utils.hpp"

namespace semaphore::native {

std::string to_string(Severity severity) {
  switch (severity) {
    case Severity::Info: return "info";
    case Severity::Low: return "low";
    case Severity::Medium: return "medium";
    case Severity::High: return "high";
    case Severity::Critical: return "critical";
  }
  return "info";
}

std::string to_string(BuildOutcome outcome) {
  switch (outcome) {
    case BuildOutcome::Unknown: return "unknown";
    case BuildOutcome::Passed: return "passed";
    case BuildOutcome::Failed: return "failed";
    case BuildOutcome::Flaky: return "flaky";
    case BuildOutcome::Cancelled: return "cancelled";
    case BuildOutcome::TimedOut: return "timed_out";
  }
  return "unknown";
}

std::string to_string(SignalKind kind) {
  switch (kind) {
    case SignalKind::Repository: return "repository";
    case SignalKind::Pipeline: return "pipeline";
    case SignalKind::Artifact: return "artifact";
    case SignalKind::Test: return "test";
    case SignalKind::Dependency: return "dependency";
    case SignalKind::Release: return "release";
    case SignalKind::Query: return "query";
    case SignalKind::Storage: return "storage";
    case SignalKind::Security: return "security";
    case SignalKind::Performance: return "performance";
  }
  return "repository";
}

Severity severity_from_text(const std::string& text) {
  std::string v = lower(trim(text));
  if (v == "critical" || v == "blocker") return Severity::Critical;
  if (v == "high" || v == "error") return Severity::High;
  if (v == "medium" || v == "warning") return Severity::Medium;
  if (v == "low") return Severity::Low;
  return Severity::Info;
}

BuildOutcome outcome_from_text(const std::string& text) {
  std::string v = lower(trim(text));
  if (v == "passed" || v == "pass" || v == "success" || v == "ok") return BuildOutcome::Passed;
  if (v == "failed" || v == "fail" || v == "failure" || v == "error") return BuildOutcome::Failed;
  if (v == "flaky" || v == "unstable") return BuildOutcome::Flaky;
  if (v == "cancelled" || v == "canceled") return BuildOutcome::Cancelled;
  if (v == "timeout" || v == "timed_out") return BuildOutcome::TimedOut;
  return BuildOutcome::Unknown;
}

Visibility visibility_from_text(const std::string& text) {
  std::string v = lower(trim(text));
  if (v == "public") return Visibility::Public;
  if (v == "private") return Visibility::Private;
  if (v == "internal") return Visibility::Internal;
  return Visibility::Unknown;
}

}  // namespace semaphore::native
