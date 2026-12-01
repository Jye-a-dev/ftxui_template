#pragma once

#include <string>

namespace ftxuicli::lib {

class FsAdapter {
 public:
  [[nodiscard]] static bool exists(const std::string& path);
  [[nodiscard]] static std::string read_text(const std::string& path);
  static void write_text(const std::string& path, const std::string& content);
};

}  // namespace ftxuicli::lib
