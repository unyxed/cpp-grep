#pragma once

#include <string_view>
bool match_pattern(std::string_view input_line, std::string_view pattern);

bool match_digit(std::string_view input_line);

bool match_alphanumeric(std::string_view input_line);

bool match_char_groups(std::string_view input_line, std::string_view pattern);
