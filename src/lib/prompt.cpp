#include "lib/prompt.hpp"

#include <cctype>
#include <cstdlib>
#include <iostream>

namespace ftxuicli::lib {

bool PromptAdapter::confirm(const std::string& message, bool default_yes, bool non_interactive) {
  const char* ci_env = std::getenv("CI");
  if (non_interactive || (ci_env != nullptr && std::string(ci_env) == "true")) {
    return default_yes;
  }

  std::cerr << message << (default_yes ? " [Y/n]: " : " [y/N]: ");
  std::string line;
  if (!std::getline(std::cin, line) || line.empty()) {
    return default_yes;
  }
  const char ch = static_cast<char>(std::tolower(static_cast<unsigned char>(line[0])));
  return ch == 'y';
}

}  // namespace ftxuicli::lib
