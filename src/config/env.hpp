#pragma once

#include <optional>
#include <stdexcept>
#include <string>

namespace ftxuicli::config {

class ValidationError : public std::runtime_error {
 public:
  explicit ValidationError(const std::string& message) : std::runtime_error(message) {}
};

struct AppConfig {
  std::string app_env = "development";
  std::string log_level = "info";
  std::string api_base_url = "http://localhost:3000/api";
};

struct CliConfigOverrides {
  std::optional<std::string> app_env;
  std::optional<std::string> log_level;
  std::optional<std::string> api_base_url;
  std::optional<std::string> config_path;
};

[[nodiscard]] AppConfig load_and_validate_config(const CliConfigOverrides& overrides);

}  // namespace ftxuicli::config
