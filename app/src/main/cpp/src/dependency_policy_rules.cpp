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

void apply_dependency_policy_rules(const std::vector<DependencyRecord>& deps, AnalysisReport& report) {
  if (deps.empty()) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_EMPTY_RULE", "no deps were available for rule evaluation", "deps", -1);
  for (std::size_t i = 0; i < deps.size(); ++i) {
    const auto& item = deps[i];
    std::string loc = item.group + ":" + item.artifact;
    if (item.group.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_000", "dependency rule 0 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_001", "dependency rule 1 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 4 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_002", "dependency rule 2 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 5 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_003", "dependency rule 3 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 6 == 4)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_004", "dependency rule 4 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_005", "dependency rule 5 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 8 == 6)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_006", "dependency rule 6 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_007", "dependency rule 7 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 3 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_008", "dependency rule 8 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 4 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_009", "dependency rule 9 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 5 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_010", "dependency rule 10 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 6 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_011", "dependency rule 11 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_012", "dependency rule 12 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 8 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_013", "dependency rule 13 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_014", "dependency rule 14 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 3 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_015", "dependency rule 15 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 4 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_016", "dependency rule 16 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 5 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_017", "dependency rule 17 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 6 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_018", "dependency rule 18 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_019", "dependency rule 19 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 8 == 4)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_020", "dependency rule 20 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_021", "dependency rule 21 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 3 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_022", "dependency rule 22 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 4 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_023", "dependency rule 23 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 5 == 4)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_024", "dependency rule 24 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 6 == 1)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_025", "dependency rule 25 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_026", "dependency rule 26 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 8 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_027", "dependency rule 27 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_028", "dependency rule 28 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 3 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_029", "dependency rule 29 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 4 == 2)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_030", "dependency rule 30 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 5 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_031", "dependency rule 31 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 6 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_032", "dependency rule 32 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_033", "dependency rule 33 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 8 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_034", "dependency rule 34 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_035", "dependency rule 35 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 3 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_036", "dependency rule 36 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 4 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_037", "dependency rule 37 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 5 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_038", "dependency rule 38 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 6 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_039", "dependency rule 39 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_040", "dependency rule 40 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 8 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_041", "dependency rule 41 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_042", "dependency rule 42 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_043", "dependency rule 43 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 4 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_044", "dependency rule 44 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 5 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_045", "dependency rule 45 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 6 == 4)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_046", "dependency rule 46 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_047", "dependency rule 47 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 8 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_048", "dependency rule 48 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_049", "dependency rule 49 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 3 == 2)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_050", "dependency rule 50 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 4 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_051", "dependency rule 51 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 5 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_052", "dependency rule 52 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 6 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_053", "dependency rule 53 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_054", "dependency rule 54 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 8 == 7)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_055", "dependency rule 55 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_056", "dependency rule 56 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 3 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_057", "dependency rule 57 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 4 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_058", "dependency rule 58 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 5 == 4)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_059", "dependency rule 59 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 6 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_060", "dependency rule 60 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_061", "dependency rule 61 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 8 == 6)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_062", "dependency rule 62 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_063", "dependency rule 63 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 3 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_064", "dependency rule 64 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 4 == 1)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_065", "dependency rule 65 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 5 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_066", "dependency rule 66 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 6 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_067", "dependency rule 67 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_068", "dependency rule 68 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 8 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_069", "dependency rule 69 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_070", "dependency rule 70 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 3 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_071", "dependency rule 71 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 4 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_072", "dependency rule 72 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 5 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_073", "dependency rule 73 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 6 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_074", "dependency rule 74 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_075", "dependency rule 75 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 8 == 4)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_076", "dependency rule 76 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_077", "dependency rule 77 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 3 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_078", "dependency rule 78 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 4 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_079", "dependency rule 79 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 5 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_080", "dependency rule 80 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 6 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_081", "dependency rule 81 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_082", "dependency rule 82 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 8 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_083", "dependency rule 83 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_084", "dependency rule 84 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_085", "dependency rule 85 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 4 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_086", "dependency rule 86 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 5 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_087", "dependency rule 87 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 6 == 4)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_088", "dependency rule 88 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_089", "dependency rule 89 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 8 == 2)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_090", "dependency rule 90 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_091", "dependency rule 91 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 3 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_092", "dependency rule 92 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 4 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_093", "dependency rule 93 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 5 == 4)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_094", "dependency rule 94 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 6 == 5)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_095", "dependency rule 95 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_096", "dependency rule 96 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 8 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_097", "dependency rule 97 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_098", "dependency rule 98 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 3 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_099", "dependency rule 99 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 4 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_100", "dependency rule 100 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 5 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_101", "dependency rule 101 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 6 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_102", "dependency rule 102 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_103", "dependency rule 103 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 8 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_104", "dependency rule 104 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_105", "dependency rule 105 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 3 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_106", "dependency rule 106 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 4 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_107", "dependency rule 107 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 5 == 3)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_108", "dependency rule 108 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 6 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_109", "dependency rule 109 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_110", "dependency rule 110 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 8 == 7)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_111", "dependency rule 111 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 2 == 0)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_112", "dependency rule 112 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 3 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_113", "dependency rule 113 raised a review signal", loc, -6);
    if (item.group.empty() && (i % 4 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_114", "dependency rule 114 raised a review signal", loc, -1);
    if (item.artifact.empty() && (i % 5 == 0)) push_rule(report, SignalKind::Dependency, Severity::Medium, "DEPENDENCY_POLICY_115", "dependency rule 115 raised a review signal", loc, -2);
    if (item.version.empty() && (i % 6 == 2)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_116", "dependency rule 116 raised a review signal", loc, -3);
    if (contains_ci(item.version, "SNAPSHOT") && (i % 7 == 5)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_117", "dependency rule 117 raised a review signal", loc, -4);
    if (item.version == "+" && (i % 8 == 6)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_118", "dependency rule 118 raised a review signal", loc, -5);
    if (contains_ci(item.scope, "test") && contains_ci(item.artifact, "android") && (i % 2 == 1)) push_rule(report, SignalKind::Dependency, Severity::Low, "DEPENDENCY_POLICY_119", "dependency rule 119 raised a review signal", loc, -6);
  }
}
}  // namespace semaphore::native