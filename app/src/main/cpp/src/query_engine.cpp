#include "semaphore_native/parsers.hpp"
#include "semaphore_native/analysis.hpp"
#include "semaphore_native/string_utils.hpp"

namespace semaphore::native {

QueryExpression parse_query_expression(std::string_view text) {
  QueryExpression expression;
  std::vector<std::string> words = split(collapse_spaces(text), ' ');
  for (std::string word : words) {
    if (word.empty()) continue;
    if (word == "AND" || word == "and") { expression.require_all = true; continue; }
    if (word == "OR" || word == "or") { expression.require_all = false; continue; }
    QueryToken token;
    if (word[0] == '-' || word[0] == '!') {
      token.negated = true;
      word = word.substr(1);
    }
    std::size_t pos = word.find(":");
    if (pos == std::string::npos) pos = word.find(">=");
    if (pos == std::string::npos) pos = word.find("<=");
    if (pos == std::string::npos) pos = word.find(">");
    if (pos == std::string::npos) pos = word.find("<");
    if (pos == std::string::npos) {
      expression.free_text += expression.free_text.empty() ? word : " " + word;
      continue;
    }
    if (word.find(">=", pos) == pos || word.find("<=", pos) == pos) {
      token.key = lower(word.substr(0, pos));
      token.op = word.substr(pos, 2);
      token.value = word.substr(pos + 2);
    } else {
      token.key = lower(word.substr(0, pos));
      token.op = word.substr(pos, 1) == ":" ? "=" : word.substr(pos, 1);
      token.value = word.substr(pos + 1);
    }
    if (!token.key.empty()) expression.tokens.push_back(token);
  }
  return expression;
}

std::string explain_query(const QueryExpression& expression) {
  std::ostringstream out;
  out << (expression.require_all ? "all" : "any") << " terms";
  if (!expression.free_text.empty()) out << "; text contains " << expression.free_text;
  for (const auto& token : expression.tokens) {
    out << "; " << (token.negated ? "not " : "") << token.key << token.op << token.value;
  }
  return out.str();
}

namespace {
bool compare_numeric(int actual, const std::string& op, const std::string& value) {
  auto parsed = parse_int64(value);
  if (!parsed) return false;
  if (op == ">") return actual > *parsed;
  if (op == "<") return actual < *parsed;
  if (op == ">=") return actual >= *parsed;
  if (op == "<=") return actual <= *parsed;
  return actual == *parsed;
}

bool match_token(const RepoRecord& repo, const QueryToken& token) {
  bool matched = false;
  if (token.key == "owner") matched = contains_ci(repo.owner, token.value);
  else if (token.key == "name") matched = contains_ci(repo.name, token.value);
  else if (token.key == "language") matched = contains_ci(repo.language, token.value);
  else if (token.key == "branch") matched = contains_ci(repo.branch, token.value);
  else if (token.key == "stars") matched = compare_numeric(repo.stars, token.op, token.value);
  else if (token.key == "forks") matched = compare_numeric(repo.forks, token.op, token.value);
  else if (token.key == "issues") matched = compare_numeric(repo.open_issues, token.op, token.value);
  else if (token.key == "archived") matched = (lower(token.value) == "true") == repo.archived;
  else if (token.key == "fork") matched = (lower(token.value) == "true") == repo.fork;
  else {
    auto it = repo.labels.find(token.key);
    matched = it != repo.labels.end() && contains_ci(it->second, token.value);
  }
  return token.negated ? !matched : matched;
}
}

std::vector<RepoRecord> filter_repositories(const std::vector<RepoRecord>& repos,
                                            const QueryExpression& query) {
  std::vector<RepoRecord> result;
  for (const auto& repo : repos) {
    bool token_result = query.require_all;
    if (query.tokens.empty()) token_result = true;
    for (const auto& token : query.tokens) {
      bool matched = match_token(repo, token);
      if (query.require_all) token_result = token_result && matched;
      else token_result = token_result || matched;
    }
    bool text_result = true;
    if (!query.free_text.empty()) {
      std::string haystack = repo.owner + " " + repo.name + " " + repo.description + " " + repo.language;
      text_result = contains_ci(haystack, query.free_text);
    }
    if (token_result && text_result) result.push_back(repo);
  }
  return result;
}

}  // namespace semaphore::native
