#include "commands/completion/completion_command.hpp"

#include <iostream>

#include "config/env.hpp"

namespace ftxuicli::commands::completion {

int run_completion_command(const std::string& shell) {
  if (shell == "bash") {
    std::cout << "_ftxuicli_completions() {\n"
                 "  local cur=\"${COMP_WORDS[COMP_CWORD]}\"\n"
                 "  COMPREPLY=($(compgen -W \"tui example completion --help --version --json "
                 "--verbose --quiet --yes --no-input --config\" -- \"$cur\"))\n"
                 "}\n"
                 "complete -F _ftxuicli_completions ftxuicli\n";
    return 0;
  }
  if (shell == "zsh") {
    std::cout << "#compdef ftxuicli\n"
                 "_ftxuicli() {\n"
                 "  local -a commands\n"
                 "  commands=('tui:Launch full-screen TUI' 'example:Run example command' "
                 "'completion:Generate completion script')\n"
                 "  _describe 'command' commands\n"
                 "}\n"
                 "compdef _ftxuicli ftxuicli\n";
    return 0;
  }
  if (shell == "fish") {
    std::cout << "complete -c ftxuicli -f -n '__fish_use_subcommand' -a 'tui' -d 'Launch "
                 "full-screen TUI'\n"
                 "complete -c ftxuicli -f -n '__fish_use_subcommand' -a 'example' -d 'Run example "
                 "command'\n"
                 "complete -c ftxuicli -f -n '__fish_use_subcommand' -a 'completion' -d 'Generate "
                 "completion script'\n";
    return 0;
  }
  if (shell == "powershell") {
    std::cout << "Register-ArgumentCompleter -Native -CommandName ftxuicli -ScriptBlock {\n"
                 "  param($wordToComplete, $commandAst, $cursorPosition)\n"
                 "  "
                 "@('tui','example','completion','--help','--version','--json','--verbose','--"
                 "quiet','--yes','--no-input') | Where-Object { $_ -like \"$wordToComplete*\" }\n"
                 "}\n";
    return 0;
  }
  throw config::ValidationError("Unsupported shell '" + shell +
                                "'. Choose one of: bash, zsh, fish, powershell.");
}

}  // namespace ftxuicli::commands::completion
