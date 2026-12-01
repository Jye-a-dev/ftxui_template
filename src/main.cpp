#include <atomic>
#include <csignal>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "commands/completion/completion_command.hpp"
#include "commands/example/example_command.hpp"
#include "commands/tui/tui_command.hpp"
#include "config/env.hpp"
#include "lib/printer.hpp"

#ifndef FTXUICLI_VERSION
#define FTXUICLI_VERSION "1.0.0"
#endif

namespace {
std::atomic<bool> g_interrupted{false};

void handle_sigint(int /*signal*/) { g_interrupted.store(true); }

void print_help() {
  std::cout << "ftxuicli - Production-ready FTXUI C++20 TUI/CLI template\n\n"
               "Usage:\n"
               "  ftxuicli [command] [options]\n\n"
               "Commands:\n"
               "  tui                 Launch full-screen interactive TUI dashboard\n"
               "  example             Run non-interactive/CI example command\n"
               "  completion <shell>  Generate shell completion (bash|zsh|fish|powershell)\n\n"
               "Global Options:\n"
               "  -h, --help          Show help and exit (non-interactive)\n"
               "  -V, --version       Show version and exit (non-interactive)\n"
               "  --json              Output structured JSON to stdout\n"
               "  -v, --verbose       Enable verbose diagnostics to stderr\n"
               "  -q, --quiet         Suppress non-error stderr messages\n"
               "  -y, --yes           Skip interactive prompts\n"
               "  --no-input          Disable interactive prompts (CI mode)\n"
               "  --config <path>     Load local configuration file\n\n"
               "Example Options:\n"
               "  -n, --name <name>   Target name to greet (default: world)\n"
               "  -c, --count <n>     Number of greetings 1-100 (default: 1)\n";
}
}  // namespace

int main(int argc, char** argv) {
  std::signal(SIGINT, handle_sigint);

  ftxuicli::commands::example::GlobalFlags globals;
  ftxuicli::commands::example::ExampleOptions example_opts;
  std::string subcommand;
  std::vector<std::string> positional;

  try {
    for (int i = 1; i < argc; ++i) {
      const std::string arg = argv[i];
      if (arg == "-h" || arg == "--help") {
        print_help();
        return 0;
      }
      if (arg == "-V" || arg == "--version") {
        std::cout << FTXUICLI_VERSION << '\n';
        return 0;
      }
      if (arg == "--json") {
        globals.json = true;
      } else if (arg == "-v" || arg == "--verbose") {
        globals.verbose = true;
      } else if (arg == "-q" || arg == "--quiet") {
        globals.quiet = true;
      } else if (arg == "-y" || arg == "--yes") {
        globals.yes = true;
        example_opts.yes = true;
      } else if (arg == "--no-input") {
        globals.no_input = true;
        example_opts.no_input = true;
      } else if (arg == "--config") {
        if (i + 1 >= argc) throw ftxuicli::config::ValidationError("--config requires a value.");
        globals.config_path = argv[++i];
      } else if (arg == "-n" || arg == "--name") {
        if (i + 1 >= argc) throw ftxuicli::config::ValidationError("--name requires a value.");
        example_opts.name = argv[++i];
      } else if (arg == "-c" || arg == "--count") {
        if (i + 1 >= argc) throw ftxuicli::config::ValidationError("--count requires a value.");
        try {
          example_opts.count = std::stoi(argv[++i]);
        } catch (...) {
          throw ftxuicli::config::ValidationError("--count must be an integer.");
        }
      } else if (!arg.empty() && arg[0] == '-') {
        throw ftxuicli::config::ValidationError("Unknown flag: " + arg);
      } else if (subcommand.empty()) {
        subcommand = arg;
      } else {
        positional.push_back(arg);
      }
    }

    int exit_code = 0;
    if (subcommand == "example") {
      exit_code = ftxuicli::commands::example::run_example_command(example_opts, globals);
    } else if (subcommand == "completion") {
      if (positional.empty()) {
        throw ftxuicli::config::ValidationError(
            "completion requires <shell>: bash, zsh, fish, or powershell.");
      }
      exit_code = ftxuicli::commands::completion::run_completion_command(positional[0]);
    } else if (subcommand == "tui" || subcommand.empty()) {
      if (globals.json || globals.yes || globals.no_input) {
        exit_code = ftxuicli::commands::example::run_example_command(example_opts, globals);
      } else {
        ftxuicli::config::CliConfigOverrides overrides;
        if (!globals.config_path.empty()) overrides.config_path = globals.config_path;
        const auto cfg = ftxuicli::config::load_and_validate_config(overrides);
        exit_code = ftxuicli::commands::tui::run_tui_command(cfg);
      }
    } else {
      throw ftxuicli::config::ValidationError("Unknown command: " + subcommand);
    }

    if (g_interrupted.load()) {
      return 130;
    }
    return exit_code;
  } catch (const ftxuicli::config::ValidationError& e) {
    const ftxuicli::lib::Printer printer({.json = globals.json, .quiet = globals.quiet});
    printer.error(e.what());
    return 2;
  } catch (const std::exception& e) {
    const ftxuicli::lib::Printer printer({.json = globals.json, .quiet = globals.quiet});
    printer.error(e.what());
    return 1;
  }
}
