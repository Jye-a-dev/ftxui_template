#pragma once

#include "commands/example/example_schemas.hpp"
#include "lib/printer.hpp"

namespace ftxuicli::commands::example {

struct GlobalFlags {
  bool json = false;
  bool verbose = false;
  bool quiet = false;
  bool yes = false;
  bool no_input = false;
  std::string config_path;
};

int run_example_command(const ExampleOptions& options, const GlobalFlags& globals);

}  // namespace ftxuicli::commands::example
