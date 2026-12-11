#include "regex.hpp"

bool match_pattern(std::string_view input_line, std::string_view pattern) {
  if (pattern.empty()) return true;
  for (std::size_t i{0}; i < input_line.size(); ++i) {
    if (match_here(input_line.substr(i), pattern))
      return true;
  }
  return false;
}

// i got 100 apples from the store (\d\d\d apples)
bool match_here(std::string_view input_line, std::string_view pattern) {
  if (pattern.empty()) return true;
  if (input_line.empty()) return false;
  if (pattern.at(0) == '\\' && pattern.size() >= 2) {
    if (pattern.at(1) == 'd' && is_digit(input_line.at(0))) {
      return match_here(input_line.substr(1), pattern.substr(2));
    }
    if (pattern.at(1) == 'w' && is_alphanumeric(input_line.at(0))) {
      return match_here(input_line.substr(1), pattern.substr(2));
    }
    return false;
  }
  if (pattern.at(0) == '[') {
    auto closing_idx = pattern.find(']');
    if (closing_idx == std::string_view::npos) return false;
    if (match_group(input_line.at(0), pattern.substr(1, closing_idx-1))) {
      return match_here(input_line.substr(1), pattern.substr(closing_idx+1));
    }
    return false;
  }
  if (pattern.at(0) == input_line.at(0)) {
    return match_here(input_line.substr(1), pattern.substr(1));
  }
  return false;
}

bool match_group(const char c, std::string_view group_chars) {
  if (group_chars.empty()) return false;
  if (group_chars.at(0) == '^') {
    return group_chars.substr(1).find(c) == std::string_view::npos;
  }
  return group_chars.find(c) != std::string_view::npos;
}

bool is_digit(const char c) {
  return ((c >= '0') && (c <='9'));
}

bool is_alphanumeric(const char c) {
  return ((c >= '0') && (c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_');
}
