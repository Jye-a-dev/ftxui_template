#include "commands/example/example_schemas.hpp"

#include "config/env.hpp"

namespace ftxuicli::commands::example {

void validate_example_options(const ExampleOptions& options) {
  if (options.name.empty()) {
    throw config::ValidationError("--name must not be empty.");
  }
  if (options.count < 1 || options.count > 100) {
    throw config::ValidationError("--count must be between 1 and 100.");
  }
}

}  // namespace ftxuicli::commands::example
