#include "commands/example/example_service.hpp"

#include <sstream>

namespace ftxuicli::commands::example {

namespace {
std::string escape_json(const std::string& input) {
  std::string out;
  out.reserve(input.size());
  for (const char c : input) {
    switch (c) {
      case '"':
        out += "\\\"";
        break;
      case '\\':
        out += "\\\\";
        break;
      case '\n':
        out += "\\n";
        break;
      case '\r':
        out += "\\r";
        break;
      case '\t':
        out += "\\t";
        break;
      default:
        out += c;
        break;
    }
  }
  return out;
}
}  // namespace

ExampleResult ExampleService::execute(const ExampleOptions& options,
                                      const config::AppConfig& app_config) const {
  return ExampleResult{
      .status = "ok",
      .name = options.name,
      .count = options.count,
      .env = app_config.app_env,
      .api_base_url = app_config.api_base_url,
  };
}

std::string ExampleService::to_json(const ExampleResult& result) {
  std::ostringstream ss;
  ss << "{"
     << "\"status\":\"" << escape_json(result.status) << "\","
     << "\"name\":\"" << escape_json(result.name) << "\","
     << "\"count\":" << result.count << ","
     << "\"env\":\"" << escape_json(result.env) << "\","
     << "\"apiBaseUrl\":\"" << escape_json(result.api_base_url) << "\""
     << "}";
  return ss.str();
}

}  // namespace ftxuicli::commands::example
