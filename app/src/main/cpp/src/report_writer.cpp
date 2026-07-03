#include "semaphore_native/analysis.hpp"
#include "semaphore_native/string_utils.hpp"

namespace semaphore::native {

std::string render_analysis_report(const AnalysisReport& report) {
  std::ostringstream out;
  out << "{\"health_score\":" << report.health_score
      << ",\"risk_score\":" << report.risk_score
      << ",\"summary\":\"" << json_escape(report.summary) << "\"";
  out << ",\"counters\":{";
  bool first = true;
  for (const auto& counter : report.counters) {
    if (!first) out << ',';
    first = false;
    out << "\"" << json_escape(counter.first) << "\":" << counter.second;
  }
  out << "},\"diagnostics\":[";
  for (std::size_t i = 0; i < report.diagnostics.size(); ++i) {
    const auto& d = report.diagnostics[i];
    if (i) out << ',';
    out << "{\"kind\":\"" << to_string(d.kind)
        << "\",\"severity\":\"" << to_string(d.severity)
        << "\",\"code\":\"" << json_escape(d.code)
        << "\",\"message\":\"" << json_escape(d.message)
        << "\",\"location\":\"" << json_escape(d.location)
        << "\",\"score_delta\":" << d.score_delta << "}";
  }
  out << "],\"recommendations\":[";
  for (std::size_t i = 0; i < report.recommendations.size(); ++i) {
    if (i) out << ',';
    out << "\"" << json_escape(report.recommendations[i]) << "\"";
  }
  out << "]}";
  return out.str();
}

std::string render_release_gate(const ReleaseGateResult& gate) {
  std::ostringstream out;
  out << "{\"release_allowed\":" << (gate.allowed ? "true" : "false")
      << ",\"confidence\":" << gate.confidence
      << ",\"blockers\":" << gate.blockers.size()
      << ",\"warnings\":" << gate.warnings.size()
      << ",\"required_actions\":[";
  for (std::size_t i = 0; i < gate.required_actions.size(); ++i) {
    if (i) out << ',';
    out << "\"" << json_escape(gate.required_actions[i]) << "\"";
  }
  out << "]}";
  return out.str();
}

}  // namespace semaphore::native
