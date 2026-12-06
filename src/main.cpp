#include <iostream>
#include <string>

bool match_pattern(const std::string &input_line, const std::string &pattern) {
  if (pattern.length() == 1) {
    return input_line.find(pattern) != std::string::npos;
  } else if (pattern.length() == 2) {
    char cclass = pattern.at(1);
    if (cclass == 'd') {
      bool found_digit{false};
      for (char c : input_line) {
        found_digit = (c >= '0' && c <= '9');
        if (found_digit)
          break;
      }
      return found_digit;
    } else if (cclass == 'w') {
      bool found_non_alphanumeric{false};
      for (char c : input_line) {
        found_non_alphanumeric =
            ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
             (c >= 'A' && c <= 'Z') || c == '_');
        if (found_non_alphanumeric)
          break;
      }
      return found_non_alphanumeric;
    }
  } else {
    throw std::runtime_error("Unhandled pattern " + pattern);
  }
}

int main(int argc, char *argv[]) {
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // You can use print statements as follows for debugging, they'll be visible
  // when running tests.
  std::cerr << "Logs from your program will appear here" << std::endl;

  if (argc != 3) {
    std::cerr << "Expected two arguments" << std::endl;
    return 1;
  }

  std::string flag = argv[1];
  std::string pattern = argv[2];

  if (flag != "-E") {
    std::cerr << "Expected first argument to be '-E'" << std::endl;
    return 1;
  }

  std::string input_line;
  std::getline(std::cin, input_line);
  std::cout << input_line << std::endl;

  try {
    if (match_pattern(input_line, pattern)) {
      return 0;
    } else {
      return 1;
    }
  } catch (const std::runtime_error &e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
}
