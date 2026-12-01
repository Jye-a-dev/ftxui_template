#pragma once

#include <string>

namespace ftxuicli::commands::example {

struct ExampleOptions {
  std::string name = "world";
  int count = 1;
  bool yes = false;
  bool no_input = false;
};

struct ExampleResult {
  std::string status = "ok";
  std::string name;
  int count = 1;
  std::string env;
  std::string api_base_url;
};

void validate_example_options(const ExampleOptions& options);

}  // namespace ftxuicli::commands::example
