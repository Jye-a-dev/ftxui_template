#include "lib/fs.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace ftxuicli::lib {

bool FsAdapter::exists(const std::string& path) {
  std::error_code ec;
  return std::filesystem::exists(path, ec);
}

std::string FsAdapter::read_text(const std::string& path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open file: " + path);
  }
  std::ostringstream ss;
  ss << file.rdbuf();
  return ss.str();
}

void FsAdapter::write_text(const std::string& path, const std::string& content) {
  std::ofstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot write file: " + path);
  }
  file << content;
}

}  // namespace ftxuicli::lib
