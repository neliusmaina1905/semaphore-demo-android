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

void apply_test_policy_rules(const std::vector<TestCaseRecord>& tests, AnalysisReport& report) {
  if (tests.empty()) push_rule(report, SignalKind::Test, Severity::Low, "TEST_EMPTY_RULE", "no tests were available for rule evaluation", "tests", -1);
  for (std::size_t i = 0; i < tests.size(); ++i) {
    const auto& item = tests[i];
    std::string loc = item.suite + "." + item.name;
    if (item.name.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_000", "test rule 0 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 3 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_001", "test rule 1 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 4 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_002", "test rule 2 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 5 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_003", "test rule 3 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 6 == 4)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_004", "test rule 4 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_005", "test rule 5 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 8 == 6)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_006", "test rule 6 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_007", "test rule 7 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 3 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_008", "test rule 8 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 4 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_009", "test rule 9 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 5 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_010", "test rule 10 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 6 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_011", "test rule 11 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_012", "test rule 12 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 8 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_013", "test rule 13 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_014", "test rule 14 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 3 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_015", "test rule 15 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 4 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_016", "test rule 16 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 5 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_017", "test rule 17 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 6 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_018", "test rule 18 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_019", "test rule 19 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 8 == 4)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_020", "test rule 20 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_021", "test rule 21 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 3 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_022", "test rule 22 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 4 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_023", "test rule 23 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 5 == 4)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_024", "test rule 24 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 6 == 1)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_025", "test rule 25 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_026", "test rule 26 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 8 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_027", "test rule 27 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_028", "test rule 28 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 3 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_029", "test rule 29 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 4 == 2)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_030", "test rule 30 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 5 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_031", "test rule 31 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 6 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_032", "test rule 32 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_033", "test rule 33 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 8 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_034", "test rule 34 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_035", "test rule 35 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 3 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_036", "test rule 36 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 4 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_037", "test rule 37 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 5 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_038", "test rule 38 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 6 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_039", "test rule 39 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_040", "test rule 40 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 8 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_041", "test rule 41 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_042", "test rule 42 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 3 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_043", "test rule 43 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 4 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_044", "test rule 44 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 5 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_045", "test rule 45 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 6 == 4)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_046", "test rule 46 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_047", "test rule 47 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 8 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_048", "test rule 48 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_049", "test rule 49 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 3 == 2)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_050", "test rule 50 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 4 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_051", "test rule 51 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 5 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_052", "test rule 52 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 6 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_053", "test rule 53 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_054", "test rule 54 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 8 == 7)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_055", "test rule 55 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_056", "test rule 56 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 3 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_057", "test rule 57 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 4 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_058", "test rule 58 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 5 == 4)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_059", "test rule 59 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 6 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_060", "test rule 60 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_061", "test rule 61 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 8 == 6)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_062", "test rule 62 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_063", "test rule 63 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 3 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_064", "test rule 64 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 4 == 1)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_065", "test rule 65 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 5 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_066", "test rule 66 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 6 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_067", "test rule 67 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_068", "test rule 68 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 8 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_069", "test rule 69 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_070", "test rule 70 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 3 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_071", "test rule 71 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 4 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_072", "test rule 72 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 5 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_073", "test rule 73 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 6 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_074", "test rule 74 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_075", "test rule 75 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 8 == 4)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_076", "test rule 76 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_077", "test rule 77 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 3 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_078", "test rule 78 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 4 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_079", "test rule 79 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 5 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_080", "test rule 80 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 6 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_081", "test rule 81 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_082", "test rule 82 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 8 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_083", "test rule 83 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_084", "test rule 84 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 3 == 1)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_085", "test rule 85 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 4 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_086", "test rule 86 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 5 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_087", "test rule 87 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 6 == 4)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_088", "test rule 88 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_089", "test rule 89 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 8 == 2)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_090", "test rule 90 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_091", "test rule 91 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 3 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_092", "test rule 92 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 4 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_093", "test rule 93 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 5 == 4)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_094", "test rule 94 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 6 == 5)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_095", "test rule 95 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_096", "test rule 96 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 8 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_097", "test rule 97 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_098", "test rule 98 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 3 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_099", "test rule 99 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 4 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_100", "test rule 100 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 5 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_101", "test rule 101 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 6 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_102", "test rule 102 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_103", "test rule 103 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 8 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_104", "test rule 104 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_105", "test rule 105 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 3 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_106", "test rule 106 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 4 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_107", "test rule 107 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 5 == 3)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_108", "test rule 108 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 6 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_109", "test rule 109 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_110", "test rule 110 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 8 == 7)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_111", "test rule 111 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 2 == 0)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_112", "test rule 112 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 3 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_113", "test rule 113 raised a review signal", loc, -6);
    if (item.name.empty() && (i % 4 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_114", "test rule 114 raised a review signal", loc, -1);
    if (item.outcome == BuildOutcome::Failed && (i % 5 == 0)) push_rule(report, SignalKind::Test, Severity::Medium, "TEST_POLICY_115", "test rule 115 raised a review signal", loc, -2);
    if (item.outcome == BuildOutcome::Flaky && (i % 6 == 2)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_116", "test rule 116 raised a review signal", loc, -3);
    if (item.duration_ms > 30000 && (i % 7 == 5)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_117", "test rule 117 raised a review signal", loc, -4);
    if (contains_ci(item.message, "timeout") && (i % 8 == 6)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_118", "test rule 118 raised a review signal", loc, -5);
    if (contains_ci(item.message, "exception") && (i % 2 == 1)) push_rule(report, SignalKind::Test, Severity::Low, "TEST_POLICY_119", "test rule 119 raised a review signal", loc, -6);
  }
}
}  // namespace semaphore::native