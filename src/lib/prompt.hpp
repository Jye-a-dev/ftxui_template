#pragma once

#include <string>

namespace ftxuicli::lib {

class PromptAdapter {
 public:
  static bool confirm(const std::string& message, bool default_yes, bool non_interactive);
};

}  // namespace ftxuicli::lib
