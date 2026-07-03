#include "semaphore_native/parsers.hpp"
#include "semaphore_native/string_utils.hpp"

namespace semaphore::native {

std::vector<TestCaseRecord> parse_test_report(std::string_view text) {
  std::vector<TestCaseRecord> tests;
  TestCaseRecord current;
  bool active = false;
  auto flush = [&]() {
    if (!active) return;
    if (current.name.empty()) current.name = "case_" + std::to_string(tests.size());
    if (current.suite.empty()) current.suite = "default";
    tests.push_back(current);
    current = TestCaseRecord{};
    active = false;
  };

  for (std::string raw : split_lines(text)) {
    std::string line = trim(raw);
    if (line.empty()) continue;
    if (starts_with(line, "<testcase")) {
      flush();
      active = true;
      auto read_attr = [&](const std::string& key) -> std::string {
        std::string token = key + "=\"";
        auto pos = line.find(token);
        if (pos == std::string::npos) return {};
        pos += token.size();
        auto end = line.find('"', pos);
        if (end == std::string::npos) return {};
        return line.substr(pos, end - pos);
      };
      current.name = read_attr("name");
      current.suite = read_attr("classname");
      auto time = parse_double(read_attr("time"));
      if (time) current.duration_ms = static_cast<std::uint64_t>(*time * 1000.0);
      current.outcome = BuildOutcome::Passed;
      if (line.find("failure") != std::string::npos || line.find("error") != std::string::npos) current.outcome = BuildOutcome::Failed;
      continue;
    }
    if (starts_with(line, "- ")) {
      flush();
      active = true;
      line = trim(line.substr(2));
    }
    auto pos = line.find(':');
    if (pos == std::string::npos) pos = line.find('=');
    if (pos == std::string::npos) {
      if (!active) active = true;
      if (current.name.empty()) current.name = line;
      else current.message += line + "\n";
      continue;
    }
    if (!active) active = true;
    std::string key = lower(trim(line.substr(0, pos)));
    std::string value = trim(line.substr(pos + 1));
    if (key == "suite" || key == "classname") current.suite = value;
    else if (key == "name" || key == "test") current.name = value;
    else if (key == "status" || key == "outcome" || key == "result") current.outcome = outcome_from_text(value);
    else if (key == "duration" || key == "duration_ms" || key == "time") current.duration_ms = static_cast<std::uint64_t>(std::max<std::int64_t>(0, parse_int64(value).value_or(0)));
    else if (key == "message" || key == "error") current.message = value;
    else if (key == "tags") current.tags = split(value, ',');
  }
  flush();
  return tests;
}

}  // namespace semaphore::native
