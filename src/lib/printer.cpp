#include "lib/printer.hpp"

#include <cstdlib>
#include <iostream>

namespace ftxuicli::lib {

Printer::Printer(PrinterOptions options) : options_(options) {
  const char* no_color_env = std::getenv("NO_COLOR");
  if (no_color_env != nullptr && std::string(no_color_env) == "1") {
    options_.no_color = true;
  }
}

bool Printer::use_color() const { return !options_.no_color && !options_.json; }

std::string Printer::colorize(const std::string& code, const std::string& text) const {
  if (!use_color()) {
    return text;
  }
  return "\033[" + code + "m" + text + "\033[0m";
}

void Printer::out(const std::string& text) const { std::cout << text << '\n'; }

void Printer::info(const std::string& message) const {
  if (options_.quiet) return;
  std::cerr << colorize("36", "[info] ") << message << '\n';
}

void Printer::success(const std::string& message) const {
  if (options_.quiet) return;
  std::cerr << colorize("32", "[ok] ") << message << '\n';
}

void Printer::warn(const std::string& message) const {
  if (options_.quiet) return;
  std::cerr << colorize("33", "[warn] ") << message << '\n';
}

void Printer::error(const std::string& message) const {
  std::cerr << colorize("31", "[error] ") << message << '\n';
}

void Printer::debug(const std::string& message) const {
  if (!options_.verbose || options_.quiet) return;
  std::cerr << colorize("90", "[debug] ") << message << '\n';
}

}  // namespace ftxuicli::lib
