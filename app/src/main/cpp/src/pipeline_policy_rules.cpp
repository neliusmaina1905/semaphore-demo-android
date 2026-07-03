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

void apply_pipeline_policy_rules(const PipelineConfig& pipeline, AnalysisReport& report) {
  int step_count = 0;
  int deploy_count = 0;
  int test_count = 0;
  int secret_count = 0;
  for (const auto& stage : pipeline.stages) {
    secret_count += static_cast<int>(stage.secrets.size());
    for (const auto& step : stage.steps) {
      ++step_count;
      if (contains_ci(step.name + step.command, "deploy")) ++deploy_count;
      if (contains_ci(step.name + step.command, "test")) ++test_count;
      if (step.command.size() > 4096) push_rule(report, SignalKind::Pipeline, Severity::Medium, "STEP_COMMAND_LARGE", "step command is unusually large", step.name, -5);
    }
  }
  if (pipeline.stages.size() < 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_000", "pipeline topology rule 0 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() > 9) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_001", "pipeline topology rule 1 identified a release-readiness concern", "pipeline", -2);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_002", "pipeline topology rule 2 identified a release-readiness concern", "pipeline", -3);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_003", "pipeline topology rule 3 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_004", "pipeline topology rule 4 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() < 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_005", "pipeline topology rule 5 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() > 8) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_006", "pipeline topology rule 6 identified a release-readiness concern", "pipeline", -7);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_007", "pipeline topology rule 7 identified a release-readiness concern", "pipeline", -1);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_008", "pipeline topology rule 8 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_009", "pipeline topology rule 9 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() < 3) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_010", "pipeline topology rule 10 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() > 13) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_011", "pipeline topology rule 11 identified a release-readiness concern", "pipeline", -5);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_012", "pipeline topology rule 12 identified a release-readiness concern", "pipeline", -6);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_013", "pipeline topology rule 13 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_014", "pipeline topology rule 14 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() < 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_015", "pipeline topology rule 15 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() > 12) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_016", "pipeline topology rule 16 identified a release-readiness concern", "pipeline", -3);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_017", "pipeline topology rule 17 identified a release-readiness concern", "pipeline", -4);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_018", "pipeline topology rule 18 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_019", "pipeline topology rule 19 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() < 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_020", "pipeline topology rule 20 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.stages.size() > 11) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_021", "pipeline topology rule 21 identified a release-readiness concern", "pipeline", -1);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_022", "pipeline topology rule 22 identified a release-readiness concern", "pipeline", -2);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_023", "pipeline topology rule 23 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_024", "pipeline topology rule 24 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() < 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_025", "pipeline topology rule 25 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() > 10) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_026", "pipeline topology rule 26 identified a release-readiness concern", "pipeline", -6);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_027", "pipeline topology rule 27 identified a release-readiness concern", "pipeline", -7);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_028", "pipeline topology rule 28 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_029", "pipeline topology rule 29 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() < 3) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_030", "pipeline topology rule 30 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() > 9) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_031", "pipeline topology rule 31 identified a release-readiness concern", "pipeline", -4);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_032", "pipeline topology rule 32 identified a release-readiness concern", "pipeline", -5);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_033", "pipeline topology rule 33 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_034", "pipeline topology rule 34 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.stages.size() < 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_035", "pipeline topology rule 35 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() > 8) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_036", "pipeline topology rule 36 identified a release-readiness concern", "pipeline", -2);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_037", "pipeline topology rule 37 identified a release-readiness concern", "pipeline", -3);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_038", "pipeline topology rule 38 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_039", "pipeline topology rule 39 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() < 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_040", "pipeline topology rule 40 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() > 13) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_041", "pipeline topology rule 41 identified a release-readiness concern", "pipeline", -7);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_042", "pipeline topology rule 42 identified a release-readiness concern", "pipeline", -1);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_043", "pipeline topology rule 43 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_044", "pipeline topology rule 44 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() < 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_045", "pipeline topology rule 45 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() > 12) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_046", "pipeline topology rule 46 identified a release-readiness concern", "pipeline", -5);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_047", "pipeline topology rule 47 identified a release-readiness concern", "pipeline", -6);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_048", "pipeline topology rule 48 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_049", "pipeline topology rule 49 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() < 3) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_050", "pipeline topology rule 50 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() > 11) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_051", "pipeline topology rule 51 identified a release-readiness concern", "pipeline", -3);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_052", "pipeline topology rule 52 identified a release-readiness concern", "pipeline", -4);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_053", "pipeline topology rule 53 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_054", "pipeline topology rule 54 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() < 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_055", "pipeline topology rule 55 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.stages.size() > 10) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_056", "pipeline topology rule 56 identified a release-readiness concern", "pipeline", -1);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_057", "pipeline topology rule 57 identified a release-readiness concern", "pipeline", -2);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_058", "pipeline topology rule 58 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_059", "pipeline topology rule 59 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() < 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_060", "pipeline topology rule 60 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() > 9) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_061", "pipeline topology rule 61 identified a release-readiness concern", "pipeline", -6);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_062", "pipeline topology rule 62 identified a release-readiness concern", "pipeline", -7);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_063", "pipeline topology rule 63 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_064", "pipeline topology rule 64 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() < 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_065", "pipeline topology rule 65 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() > 8) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_066", "pipeline topology rule 66 identified a release-readiness concern", "pipeline", -4);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_067", "pipeline topology rule 67 identified a release-readiness concern", "pipeline", -5);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_068", "pipeline topology rule 68 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_069", "pipeline topology rule 69 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.stages.size() < 3) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_070", "pipeline topology rule 70 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() > 13) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_071", "pipeline topology rule 71 identified a release-readiness concern", "pipeline", -2);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_072", "pipeline topology rule 72 identified a release-readiness concern", "pipeline", -3);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_073", "pipeline topology rule 73 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_074", "pipeline topology rule 74 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() < 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_075", "pipeline topology rule 75 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() > 12) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_076", "pipeline topology rule 76 identified a release-readiness concern", "pipeline", -7);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_077", "pipeline topology rule 77 identified a release-readiness concern", "pipeline", -1);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_078", "pipeline topology rule 78 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_079", "pipeline topology rule 79 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() < 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_080", "pipeline topology rule 80 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() > 11) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_081", "pipeline topology rule 81 identified a release-readiness concern", "pipeline", -5);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_082", "pipeline topology rule 82 identified a release-readiness concern", "pipeline", -6);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_083", "pipeline topology rule 83 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_084", "pipeline topology rule 84 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() < 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_085", "pipeline topology rule 85 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() > 10) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_086", "pipeline topology rule 86 identified a release-readiness concern", "pipeline", -3);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_087", "pipeline topology rule 87 identified a release-readiness concern", "pipeline", -4);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_088", "pipeline topology rule 88 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_089", "pipeline topology rule 89 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() < 3) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_090", "pipeline topology rule 90 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.stages.size() > 9) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_091", "pipeline topology rule 91 identified a release-readiness concern", "pipeline", -1);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_092", "pipeline topology rule 92 identified a release-readiness concern", "pipeline", -2);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_093", "pipeline topology rule 93 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_094", "pipeline topology rule 94 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() < 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_095", "pipeline topology rule 95 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() > 8) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_096", "pipeline topology rule 96 identified a release-readiness concern", "pipeline", -6);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_097", "pipeline topology rule 97 identified a release-readiness concern", "pipeline", -7);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_098", "pipeline topology rule 98 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_099", "pipeline topology rule 99 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() < 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_100", "pipeline topology rule 100 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() > 13) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_101", "pipeline topology rule 101 identified a release-readiness concern", "pipeline", -4);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_102", "pipeline topology rule 102 identified a release-readiness concern", "pipeline", -5);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_103", "pipeline topology rule 103 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_104", "pipeline topology rule 104 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.stages.size() < 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_105", "pipeline topology rule 105 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() > 12) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_106", "pipeline topology rule 106 identified a release-readiness concern", "pipeline", -2);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_107", "pipeline topology rule 107 identified a release-readiness concern", "pipeline", -3);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_108", "pipeline topology rule 108 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_109", "pipeline topology rule 109 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() < 3) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_110", "pipeline topology rule 110 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() > 11) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_111", "pipeline topology rule 111 identified a release-readiness concern", "pipeline", -7);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_112", "pipeline topology rule 112 identified a release-readiness concern", "pipeline", -1);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_113", "pipeline topology rule 113 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_114", "pipeline topology rule 114 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() < 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_115", "pipeline topology rule 115 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() > 10) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_116", "pipeline topology rule 116 identified a release-readiness concern", "pipeline", -5);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_117", "pipeline topology rule 117 identified a release-readiness concern", "pipeline", -6);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_118", "pipeline topology rule 118 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_119", "pipeline topology rule 119 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.stages.size() < 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_120", "pipeline topology rule 120 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() > 9) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_121", "pipeline topology rule 121 identified a release-readiness concern", "pipeline", -3);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_122", "pipeline topology rule 122 identified a release-readiness concern", "pipeline", -4);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_123", "pipeline topology rule 123 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_124", "pipeline topology rule 124 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.stages.size() < 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_125", "pipeline topology rule 125 identified a release-readiness concern", "pipeline", -7);
  if (pipeline.stages.size() > 8) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_126", "pipeline topology rule 126 identified a release-readiness concern", "pipeline", -1);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_127", "pipeline topology rule 127 identified a release-readiness concern", "pipeline", -2);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_128", "pipeline topology rule 128 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 0) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_129", "pipeline topology rule 129 identified a release-readiness concern", "pipeline", -4);
  if (pipeline.stages.size() < 3) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_130", "pipeline topology rule 130 identified a release-readiness concern", "pipeline", -5);
  if (pipeline.stages.size() > 13) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_131", "pipeline topology rule 131 identified a release-readiness concern", "pipeline", -6);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_132", "pipeline topology rule 132 identified a release-readiness concern", "pipeline", -7);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_133", "pipeline topology rule 133 identified a release-readiness concern", "pipeline", -1);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 2) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_134", "pipeline topology rule 134 identified a release-readiness concern", "pipeline", -2);
  if (pipeline.stages.size() < 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_135", "pipeline topology rule 135 identified a release-readiness concern", "pipeline", -3);
  if (pipeline.stages.size() > 12) push_rule(report, SignalKind::Pipeline, Severity::Medium, "PIPELINE_POLICY_136", "pipeline topology rule 136 identified a release-readiness concern", "pipeline", -4);
  if (!pipeline.has_cache && pipeline.stages.size() >= 4) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_137", "pipeline topology rule 137 identified a release-readiness concern", "pipeline", -5);
  if ((deploy_count > 0) && pipeline.global_env.empty()) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_138", "pipeline topology rule 138 identified a release-readiness concern", "pipeline", -6);
  if (pipeline.agent_machine.empty() && pipeline.stages.size() > 1) push_rule(report, SignalKind::Pipeline, Severity::Low, "PIPELINE_POLICY_139", "pipeline topology rule 139 identified a release-readiness concern", "pipeline", -7);
  if (deploy_count > 0 && test_count == 0) push_rule(report, SignalKind::Release, Severity::High, "DEPLOY_WITHOUT_TEST_POLICY", "deploy stage has no visible test gate", "pipeline", -18);
  if (secret_count > 0 && pipeline.global_env.empty()) push_rule(report, SignalKind::Security, Severity::Medium, "SECRET_CONTEXT_UNSCOPED", "stage secrets are present without global environment context", "pipeline", -8);
}
}  // namespace semaphore::native