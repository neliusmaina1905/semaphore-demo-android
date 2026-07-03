#pragma once
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace semaphore::native {

std::string trim(std::string_view input);
std::string lower(std::string_view input);
std::string upper(std::string_view input);
std::vector<std::string> split(std::string_view input, char delimiter);
std::vector<std::string> split_lines(std::string_view input);
bool starts_with(std::string_view value, std::string_view prefix);
bool ends_with(std::string_view value, std::string_view suffix);
bool contains_ci(std::string_view value, std::string_view needle);
std::string collapse_spaces(std::string_view value);
std::optional<std::int64_t> parse_int64(std::string_view text);
std::optional<double> parse_double(std::string_view text);
std::map<std::string, std::string> parse_key_value_lines(std::string_view text);
std::string json_escape(std::string_view text);
std::string stable_hash_hex(std::string_view text);
std::string normalize_path(std::string_view text);
std::vector<std::string> tokenize_words(std::string_view text);

}  // namespace semaphore::native
