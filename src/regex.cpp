#include "regex.hpp"
#include <stdexcept>
#include <string>
#include <iostream>

bool match_pattern(std::string_view input_line, std::string_view pattern) {
  if (pattern.length() == 1) {
    return input_line.find(pattern) != std::string::npos;
  } else if (pattern.length() == 2 && pattern.at(0) == '\\') {
    auto cclass = pattern.at(1);
    switch (cclass) {
    case 'd':
      return match_digit(input_line);
    case 'w':
      return match_alphanumeric(input_line);
    default:
      throw std::runtime_error("unhandled pattern " + static_cast<std::string>(pattern));
    }
  } else if (pattern.length() >= 2 && pattern.front() == '[' && pattern.back() == ']') {
    return match_char_groups(input_line, pattern);
  } else {
    throw std::runtime_error("unhandled pattern " + static_cast<std::string>(pattern));
  }
  return false;
}

bool match_digit(std::string_view input_line) {
  for (char c : input_line) {
    if (c >= '0' && c <= '9')
      return true;
  }
  return false;
}

bool match_alphanumeric(std::string_view input_line) {
  for (auto c : input_line) {
    if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_') {
      return true;
    }
  }
  return false;
}

bool match_char_groups(std::string_view input_line, std::string_view pattern) {
  return input_line.find_first_of(pattern.substr(1, pattern.length() - 2)) != std::string::npos;
}
