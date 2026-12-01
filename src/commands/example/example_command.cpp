#include "commands/example/example_command.hpp"

#include "commands/example/example_schemas.hpp"
#include "commands/example/example_service.hpp"
#include "config/env.hpp"
#include "lib/prompt.hpp"

namespace ftxuicli::commands::example {

int run_example_command(const ExampleOptions& options, const GlobalFlags& globals) {
  validate_example_options(options);

  config::CliConfigOverrides overrides;
  if (!globals.config_path.empty()) {
    overrides.config_path = globals.config_path;
  }
  const auto cfg = config::load_and_validate_config(overrides);

  const lib::Printer printer(lib::PrinterOptions{
      .json = globals.json,
      .verbose = globals.verbose,
      .quiet = globals.quiet,
  });

  printer.debug("Resolved APP_ENV=" + cfg.app_env + ", API_BASE_URL=" + cfg.api_base_url);

  const bool non_interactive =
      options.yes || options.no_input || globals.yes || globals.no_input || globals.json;
  if (!lib::PromptAdapter::confirm("Proceed with example execution?", true, non_interactive)) {
    printer.warn("Execution cancelled by user.");
    return 0;
  }

  const ExampleService service;
  const auto result = service.execute(options, cfg);

  if (globals.json) {
    printer.out(ExampleService::to_json(result));
  } else {
    printer.success("Executed example for '" + result.name +
                    "' (count=" + std::to_string(result.count) + ")");
    for (int i = 1; i <= result.count; ++i) {
      printer.out("[" + std::to_string(i) + "] Hello, " + result.name + " (" + result.env + ")");
    }
  }
  return 0;
}

}  // namespace ftxuicli::commands::example
