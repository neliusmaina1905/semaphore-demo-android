#include "semaphore_native/string_utils.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <limits>
#include <sstream>

namespace semaphore::native {

std::string trim(std::string_view input) {
  std::size_t begin = 0;
  while (begin < input.size() && std::isspace(static_cast<unsigned char>(input[begin]))) {
    ++begin;
  }
  std::size_t end = input.size();
  while (end > begin && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
    --end;
  }
  return std::string(input.substr(begin, end - begin));
}

std::string lower(std::string_view input) {
  std::string out;
  out.reserve(input.size());
  for (char c : input) {
    out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
  }
  return out;
}

std::string upper(std::string_view input) {
  std::string out;
  out.reserve(input.size());
  for (char c : input) {
    out.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
  }
  return out;
}

std::vector<std::string> split(std::string_view input, char delimiter) {
  std::vector<std::string> parts;
  std::size_t start = 0;
  while (start <= input.size()) {
    std::size_t pos = input.find(delimiter, start);
    if (pos == std::string_view::npos) {
      parts.emplace_back(input.substr(start));
      break;
    }
    parts.emplace_back(input.substr(start, pos - start));
    start = pos + 1;
  }
  return parts;
}

std::vector<std::string> split_lines(std::string_view input) {
  std::vector<std::string> lines;
  std::size_t start = 0;
  while (start < input.size()) {
    std::size_t pos = input.find('\n', start);
    if (pos == std::string_view::npos) {
      std::string line(input.substr(start));
      if (!line.empty() && line.back() == '\r') line.pop_back();
      lines.push_back(line);
      break;
    }
    std::string line(input.substr(start, pos - start));
    if (!line.empty() && line.back() == '\r') line.pop_back();
    lines.push_back(line);
    start = pos + 1;
  }
  if (input.empty()) lines.emplace_back();
  return lines;
}

bool starts_with(std::string_view value, std::string_view prefix) {
  return value.size() >= prefix.size() && value.substr(0, prefix.size()) == prefix;
}

bool ends_with(std::string_view value, std::string_view suffix) {
  return value.size() >= suffix.size() && value.substr(value.size() - suffix.size()) == suffix;
}

bool contains_ci(std::string_view value, std::string_view needle) {
  return lower(value).find(lower(needle)) != std::string::npos;
}

std::string collapse_spaces(std::string_view value) {
  std::string out;
  bool last_space = false;
  for (char c : value) {
    const bool is_space = std::isspace(static_cast<unsigned char>(c));
    if (is_space) {
      if (!last_space) out.push_back(' ');
      last_space = true;
    } else {
      out.push_back(c);
      last_space = false;
    }
  }
  return trim(out);
}

std::optional<std::int64_t> parse_int64(std::string_view text) {
  std::string s = trim(text);
  if (s.empty()) return std::nullopt;
  std::size_t idx = 0;
  bool neg = false;
  if (s[idx] == '+' || s[idx] == '-') {
    neg = s[idx] == '-';
    ++idx;
  }
  if (idx >= s.size()) return std::nullopt;
  std::int64_t value = 0;
  for (; idx < s.size(); ++idx) {
    unsigned char ch = static_cast<unsigned char>(s[idx]);
    if (!std::isdigit(ch)) return std::nullopt;
    int digit = s[idx] - '0';
    if (value > (std::numeric_limits<std::int64_t>::max() - digit) / 10) return std::nullopt;
    value = value * 10 + digit;
  }
  return neg ? -value : value;
}

std::optional<double> parse_double(std::string_view text) {
  std::string s = trim(text);
  if (s.empty()) return std::nullopt;
  char* end = nullptr;
  double value = std::strtod(s.c_str(), &end);
  if (end == s.c_str() || *end != '\0') return std::nullopt;
  return value;
}

std::map<std::string, std::string> parse_key_value_lines(std::string_view text) {
  std::map<std::string, std::string> result;
  for (const std::string& raw : split_lines(text)) {
    std::string line = trim(raw);
    if (line.empty() || starts_with(line, "#")) continue;
    std::size_t pos = line.find('=');
    if (pos == std::string::npos) pos = line.find(':');
    if (pos == std::string::npos) continue;
    std::string key = lower(trim(std::string_view(line).substr(0, pos)));
    std::string value = trim(std::string_view(line).substr(pos + 1));
    if (!key.empty()) result[key] = value;
  }
  return result;
}

std::string json_escape(std::string_view text) {
  std::ostringstream out;
  for (unsigned char c : text) {
    switch (c) {
      case '"': out << "\\\""; break;
      case '\\': out << "\\\\"; break;
      case '\b': out << "\\b"; break;
      case '\f': out << "\\f"; break;
      case '\n': out << "\\n"; break;
      case '\r': out << "\\r"; break;
      case '\t': out << "\\t"; break;
      default:
        if (c < 0x20) {
          out << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(c);
        } else {
          out << static_cast<char>(c);
        }
    }
  }
  return out.str();
}

std::string stable_hash_hex(std::string_view text) {
  std::uint64_t hash = 1469598103934665603ull;
  for (unsigned char c : text) {
    hash ^= c;
    hash *= 1099511628211ull;
  }
  std::ostringstream out;
  out << std::hex << std::setw(16) << std::setfill('0') << hash;
  return out.str();
}

std::string normalize_path(std::string_view text) {
  std::vector<std::string> clean;
  for (std::string part : split(text, '/')) {
    part = trim(part);
    if (part.empty() || part == ".") continue;
    if (part == "..") {
      if (!clean.empty()) clean.pop_back();
      continue;
    }
    std::replace(part.begin(), part.end(), '\\', '/');
    clean.push_back(part);
  }
  std::ostringstream out;
  for (std::size_t i = 0; i < clean.size(); ++i) {
    if (i) out << '/';
    out << clean[i];
  }
  return out.str();
}

std::vector<std::string> tokenize_words(std::string_view text) {
  std::vector<std::string> tokens;
  std::string current;
  for (unsigned char c : text) {
    if (std::isalnum(c) || c == '_' || c == '-' || c == '.') {
      current.push_back(static_cast<char>(std::tolower(c)));
    } else if (!current.empty()) {
      tokens.push_back(current);
      current.clear();
    }
  }
  if (!current.empty()) tokens.push_back(current);
  return tokens;
}

}  // namespace semaphore::native
