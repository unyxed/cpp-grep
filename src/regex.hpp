#pragma once

#include <string_view>

// match_pattern: search for "pattern" anywhere in "input_line"
bool match_pattern(std::string_view input_line, std::string_view pattern);

// match_here: search for "pattern" at the very beginning of "input_line"
bool match_here(std::string_view input_line, std::string_view pattern);

bool match_group(const char c, std::string_view group_chars);

bool is_digit(const char c);

bool is_alphanumeric(const char c);
