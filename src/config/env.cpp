#include "config/env.hpp"

#include <cstdlib>
#include <unordered_map>
#include <vector>

#include "lib/config_loader.hpp"
#include "lib/fs.hpp"

namespace ftxuicli::config {

namespace {
std::optional<std::string> get_os_env(const char* name) {
  const char* val = std::getenv(name);
  if (val == nullptr || std::string(val).empty()) {
    return std::nullopt;
  }
  return std::string(val);
}

void apply_if_present(std::string& target, const std::unordered_map<std::string, std::string>& map,
                      const std::string& key) {
  auto it = map.find(key);
  if (it != map.end() && !it->second.empty()) {
    target = it->second;
  }
}
}  // namespace

AppConfig load_and_validate_config(const CliConfigOverrides& overrides) {
  AppConfig cfg;

  std::vector<std::string> candidate_files = {".ftxuiclirc", "config.toml"};
  if (overrides.config_path.has_value() && !overrides.config_path->empty()) {
    if (!lib::FsAdapter::exists(*overrides.config_path)) {
      throw ValidationError("Config file not found: " + *overrides.config_path);
    }
    candidate_files.push_back(*overrides.config_path);
  }
  for (const auto& file : candidate_files) {
    auto kv = lib::ConfigLoader::parse_key_value_file(file);
    apply_if_present(cfg.app_env, kv, "APP_ENV");
    apply_if_present(cfg.log_level, kv, "LOG_LEVEL");
    apply_if_present(cfg.api_base_url, kv, "API_BASE_URL");
    apply_if_present(cfg.app_env, kv, "app_env");
    apply_if_present(cfg.log_level, kv, "log_level");
    apply_if_present(cfg.api_base_url, kv, "api_base_url");
  }

  auto dotenv = lib::ConfigLoader::parse_key_value_file(".env");
  apply_if_present(cfg.app_env, dotenv, "APP_ENV");
  apply_if_present(cfg.log_level, dotenv, "LOG_LEVEL");
  apply_if_present(cfg.api_base_url, dotenv, "API_BASE_URL");

  if (auto v = get_os_env("APP_ENV")) cfg.app_env = *v;
  if (auto v = get_os_env("LOG_LEVEL")) cfg.log_level = *v;
  if (auto v = get_os_env("API_BASE_URL")) cfg.api_base_url = *v;

  if (overrides.app_env.has_value() && !overrides.app_env->empty())
    cfg.app_env = *overrides.app_env;
  if (overrides.log_level.has_value() && !overrides.log_level->empty()) {
    cfg.log_level = *overrides.log_level;
  }
  if (overrides.api_base_url.has_value() && !overrides.api_base_url->empty()) {
    cfg.api_base_url = *overrides.api_base_url;
  }

  if (cfg.app_env != "development" && cfg.app_env != "staging" && cfg.app_env != "production") {
    throw ValidationError("Invalid APP_ENV: '" + cfg.app_env +
                          "'. Expected one of: development, staging, production.");
  }
  if (cfg.log_level != "debug" && cfg.log_level != "info" && cfg.log_level != "warn" &&
      cfg.log_level != "error") {
    throw ValidationError("Invalid LOG_LEVEL: '" + cfg.log_level +
                          "'. Expected one of: debug, info, warn, error.");
  }
  if (cfg.api_base_url.rfind("http://", 0) != 0 && cfg.api_base_url.rfind("https://", 0) != 0) {
    throw ValidationError("Invalid API_BASE_URL: '" + cfg.api_base_url +
                          "'. Must start with http:// or https://.");
  }

  return cfg;
}

}  // namespace ftxuicli::config
