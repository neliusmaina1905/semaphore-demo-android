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

void apply_artifact_policy_rules(const std::vector<ArtifactRecord>& artifacts, AnalysisReport& report) {
  if (artifacts.empty()) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_EMPTY_RULE", "no artifacts were available for rule evaluation", "artifacts", -1);
  for (std::size_t i = 0; i < artifacts.size(); ++i) {
    const auto& item = artifacts[i];
    std::string loc = item.path.empty() ? std::string("artifact") + std::to_string(i) : item.path;
    if (item.size_bytes == 0 && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_000", "artifact rule 0 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_001", "artifact rule 1 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 4 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_002", "artifact rule 2 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 5 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_003", "artifact rule 3 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 6 == 4)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_004", "artifact rule 4 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_005", "artifact rule 5 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 8 == 6)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_006", "artifact rule 6 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_007", "artifact rule 7 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 3 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_008", "artifact rule 8 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 4 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_009", "artifact rule 9 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 5 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_010", "artifact rule 10 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 6 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_011", "artifact rule 11 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_012", "artifact rule 12 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 8 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_013", "artifact rule 13 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_014", "artifact rule 14 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 3 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_015", "artifact rule 15 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 4 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_016", "artifact rule 16 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 5 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_017", "artifact rule 17 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 6 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_018", "artifact rule 18 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_019", "artifact rule 19 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 8 == 4)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_020", "artifact rule 20 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_021", "artifact rule 21 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_022", "artifact rule 22 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 4 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_023", "artifact rule 23 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 5 == 4)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_024", "artifact rule 24 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 6 == 1)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_025", "artifact rule 25 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_026", "artifact rule 26 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 8 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_027", "artifact rule 27 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_028", "artifact rule 28 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 3 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_029", "artifact rule 29 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 4 == 2)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_030", "artifact rule 30 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 5 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_031", "artifact rule 31 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 6 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_032", "artifact rule 32 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_033", "artifact rule 33 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 8 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_034", "artifact rule 34 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_035", "artifact rule 35 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 3 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_036", "artifact rule 36 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 4 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_037", "artifact rule 37 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 5 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_038", "artifact rule 38 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 6 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_039", "artifact rule 39 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_040", "artifact rule 40 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 8 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_041", "artifact rule 41 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_042", "artifact rule 42 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_043", "artifact rule 43 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 4 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_044", "artifact rule 44 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 5 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_045", "artifact rule 45 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 6 == 4)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_046", "artifact rule 46 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_047", "artifact rule 47 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 8 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_048", "artifact rule 48 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_049", "artifact rule 49 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 3 == 2)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_050", "artifact rule 50 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 4 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_051", "artifact rule 51 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 5 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_052", "artifact rule 52 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 6 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_053", "artifact rule 53 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_054", "artifact rule 54 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 8 == 7)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_055", "artifact rule 55 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_056", "artifact rule 56 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 3 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_057", "artifact rule 57 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 4 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_058", "artifact rule 58 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 5 == 4)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_059", "artifact rule 59 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 6 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_060", "artifact rule 60 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_061", "artifact rule 61 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 8 == 6)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_062", "artifact rule 62 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_063", "artifact rule 63 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_064", "artifact rule 64 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 4 == 1)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_065", "artifact rule 65 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 5 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_066", "artifact rule 66 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 6 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_067", "artifact rule 67 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_068", "artifact rule 68 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 8 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_069", "artifact rule 69 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_070", "artifact rule 70 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 3 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_071", "artifact rule 71 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 4 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_072", "artifact rule 72 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 5 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_073", "artifact rule 73 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 6 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_074", "artifact rule 74 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_075", "artifact rule 75 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 8 == 4)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_076", "artifact rule 76 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_077", "artifact rule 77 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 3 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_078", "artifact rule 78 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 4 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_079", "artifact rule 79 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 5 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_080", "artifact rule 80 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 6 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_081", "artifact rule 81 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_082", "artifact rule 82 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 8 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_083", "artifact rule 83 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_084", "artifact rule 84 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_085", "artifact rule 85 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 4 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_086", "artifact rule 86 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 5 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_087", "artifact rule 87 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 6 == 4)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_088", "artifact rule 88 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_089", "artifact rule 89 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 8 == 2)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_090", "artifact rule 90 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_091", "artifact rule 91 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 3 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_092", "artifact rule 92 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 4 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_093", "artifact rule 93 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 5 == 4)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_094", "artifact rule 94 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 6 == 5)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_095", "artifact rule 95 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_096", "artifact rule 96 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 8 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_097", "artifact rule 97 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_098", "artifact rule 98 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 3 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_099", "artifact rule 99 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 4 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_100", "artifact rule 100 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 5 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_101", "artifact rule 101 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 6 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_102", "artifact rule 102 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_103", "artifact rule 103 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 8 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_104", "artifact rule 104 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_105", "artifact rule 105 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 3 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_106", "artifact rule 106 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 4 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_107", "artifact rule 107 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 5 == 3)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_108", "artifact rule 108 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 6 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_109", "artifact rule 109 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_110", "artifact rule 110 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 8 == 7)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_111", "artifact rule 111 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 2 == 0)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_112", "artifact rule 112 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 3 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_113", "artifact rule 113 raised a review signal", loc, -6);
    if (item.size_bytes == 0 && (i % 4 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_114", "artifact rule 114 raised a review signal", loc, -1);
    if (item.checksum.empty() && (i % 5 == 0)) push_rule(report, SignalKind::Artifact, Severity::Medium, "ARTIFACT_POLICY_115", "artifact rule 115 raised a review signal", loc, -2);
    if (contains_ci(item.path, "debug") && contains_ci(item.kind, "android") && (i % 6 == 2)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_116", "artifact rule 116 raised a review signal", loc, -3);
    if (contains_ci(item.path, "mapping") && (i % 7 == 5)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_117", "artifact rule 117 raised a review signal", loc, -4);
    if (item.content_type.empty() && (i % 8 == 6)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_118", "artifact rule 118 raised a review signal", loc, -5);
    if (item.size_bytes > 200000000 && (i % 2 == 1)) push_rule(report, SignalKind::Artifact, Severity::Low, "ARTIFACT_POLICY_119", "artifact rule 119 raised a review signal", loc, -6);
  }
}
}  // namespace semaphore::native