#include "semaphore_native/parsers.hpp"
#include "semaphore_native/string_utils.hpp"

#include <set>

namespace semaphore::native {

namespace {
int indentation_of(const std::string& line) {
  int count = 0;
  for (char c : line) {
    if (c == ' ') ++count;
    else if (c == '\t') count += 2;
    else break;
  }
  return count;
}

std::string unquote(std::string value) {
  value = trim(value);
  if (value.size() >= 2 && ((value.front() == '"' && value.back() == '"') ||
                            (value.front() == '\'' && value.back() == '\''))) {
    return value.substr(1, value.size() - 2);
  }
  return value;
}

bool yaml_truthy(const std::string& value) {
  std::string v = lower(trim(value));
  return v == "true" || v == "yes" || v == "on" || v == "1";
}
}

PipelineConfig parse_pipeline_config(std::string_view text) {
  PipelineConfig config;
  PipelineStage* current_stage = nullptr;
  BuildStep* current_step = nullptr;
  std::string section;
  std::vector<std::string> lines = split_lines(text);
  for (std::size_t index = 0; index < lines.size(); ++index) {
    std::string raw = lines[index];
    std::string line = trim(raw);
    if (line.empty() || starts_with(line, "#")) continue;
    int indent = indentation_of(raw);
    if (starts_with(line, "name:")) {
      std::string value = unquote(line.substr(5));
      if (indent == 0) config.name = value;
      else if (current_step) current_step->name = value;
      else if (current_stage) current_stage->name = value;
      continue;
    }
    if (starts_with(line, "machine_type:") || starts_with(line, "machine:")) {
      auto pos = line.find(':');
      config.agent_machine = unquote(line.substr(pos + 1));
      continue;
    }
    if (line == "blocks:" || line == "stages:") {
      section = "stages";
      current_stage = nullptr;
      current_step = nullptr;
      continue;
    }
    if (line == "task:" || line == "jobs:" || line == "steps:") {
      section = "steps";
      current_step = nullptr;
      continue;
    }
    if (line == "env_vars:" || line == "environment:") {
      section = "environment";
      continue;
    }
    if (starts_with(line, "- name:")) {
      std::string value = unquote(line.substr(7));
      if (section == "stages" || indent <= 2) {
        config.stages.push_back(PipelineStage{});
        current_stage = &config.stages.back();
        current_stage->name = value;
        current_step = nullptr;
      } else {
        if (!current_stage) {
          config.stages.push_back(PipelineStage{});
          current_stage = &config.stages.back();
          current_stage->name = "default";
        }
        current_stage->steps.push_back(BuildStep{});
        current_step = &current_stage->steps.back();
        current_step->name = value;
      }
      continue;
    }
    if (starts_with(line, "commands:") || starts_with(line, "prologue:") || starts_with(line, "epilogue:")) {
      section = "commands";
      continue;
    }
    if (starts_with(line, "- ") && section == "commands") {
      if (!current_stage) {
        config.stages.push_back(PipelineStage{});
        current_stage = &config.stages.back();
        current_stage->name = "default";
      }
      if (!current_step) {
        current_stage->steps.push_back(BuildStep{});
        current_step = &current_stage->steps.back();
        current_step->name = "command";
      }
      current_step->command += unquote(line.substr(2));
      current_step->command.push_back('\n');
      continue;
    }
    if (starts_with(line, "command:")) {
      if (!current_stage) {
        config.stages.push_back(PipelineStage{});
        current_stage = &config.stages.back();
        current_stage->name = "default";
      }
      if (!current_step) {
        current_stage->steps.push_back(BuildStep{});
        current_step = &current_stage->steps.back();
        current_step->name = "command";
      }
      current_step->command = unquote(line.substr(8));
      continue;
    }
    if (starts_with(line, "timeout:")) {
      if (current_step) {
        current_step->timeout_seconds = static_cast<int>(parse_int64(line.substr(8)).value_or(0));
      }
      continue;
    }
    if (starts_with(line, "allow_failure:")) {
      if (current_step) current_step->allow_failure = yaml_truthy(line.substr(14));
      continue;
    }
    if (contains_ci(line, "cache") || contains_ci(line, "restore_cache") || contains_ci(line, "store_cache")) {
      config.has_cache = true;
    }
    if (contains_ci(line, "deploy") || contains_ci(line, "promote") || contains_ci(line, "release")) {
      config.has_deploy = true;
    }
    auto pos = line.find(':');
    if (pos != std::string::npos) {
      std::string key = lower(trim(line.substr(0, pos)));
      std::string value = unquote(line.substr(pos + 1));
      if (section == "environment" && !key.empty()) {
        if (current_step) current_step->environment[key] = value;
        else config.global_env[key] = value;
      } else if (current_stage && !key.empty()) {
        current_stage->metadata[key] = value;
      }
    }
  }
  if (config.stages.empty()) {
    config.stages.push_back(PipelineStage{});
    config.stages.back().name = config.name.empty() ? "default" : config.name;
  }
  return config;
}

}  // namespace semaphore::native
