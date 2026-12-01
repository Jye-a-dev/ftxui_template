#include "lib/config_loader.hpp"

#include <sstream>

#include "lib/fs.hpp"

namespace ftxuicli::lib {

namespace {
std::string trim(const std::string& s) {
  const auto start = s.find_first_not_of(" \t\r\n");
  if (start == std::string::npos) return "";
  const auto end = s.find_last_not_of(" \t\r\n");
  return s.substr(start, end - start + 1);
}

std::string unquote(const std::string& s) {
  if (s.size() >= 2 &&
      ((s.front() == '"' && s.back() == '"') || (s.front() == '\'' && s.back() == '\''))) {
    return s.substr(1, s.size() - 2);
  }
  return s;
}
}  // namespace

std::unordered_map<std::string, std::string> ConfigLoader::parse_key_value_file(
    const std::string& path) {
  std::unordered_map<std::string, std::string> result;
  if (!FsAdapter::exists(path)) {
    return result;
  }

  std::istringstream stream(FsAdapter::read_text(path));
  std::string line;
  while (std::getline(stream, line)) {
    const std::string cleaned = trim(line);
    if (cleaned.empty() || cleaned[0] == '#' || cleaned[0] == ';' || cleaned[0] == '[') {
      continue;
    }
    const auto eq_pos = cleaned.find('=');
    if (eq_pos == std::string::npos) {
      continue;
    }
    const std::string key = trim(cleaned.substr(0, eq_pos));
    const std::string val = unquote(trim(cleaned.substr(eq_pos + 1)));
    if (!key.empty()) {
      result[key] = val;
    }
  }
  return result;
}

}  // namespace ftxuicli::lib
