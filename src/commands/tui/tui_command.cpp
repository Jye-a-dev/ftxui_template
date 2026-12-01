#include "commands/tui/tui_command.hpp"

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <vector>

namespace ftxuicli::commands::tui {

int run_tui_command(const config::AppConfig& cfg) {
  using namespace ftxui;

  auto screen = ScreenInteractive::Fullscreen();

  int selected = 0;
  std::vector<std::string> entries = {
      "Overview (Environment & Config)",
      "Example Service Runner",
      "Quit (q / Esc)",
  };
  auto menu = Menu(&entries, &selected);

  auto quit_btn = Button("Exit TUI", screen.ExitLoopClosure());
  auto container = Container::Vertical({menu, quit_btn});

  auto renderer = Renderer(container, [&] {
    auto header = hbox({
                      text(" ftxuicli ") | bold | inverted,
                      text("  Full-Screen TUI Dashboard  ") | bold,
                      filler(),
                      text("ENV: " + cfg.app_env) | color(Color::Green),
                  }) |
                  border;

    auto sidebar = vbox({
                       text("Navigation") | bold | underlined,
                       menu->Render(),
                       separator(),
                       quit_btn->Render(),
                   }) |
                   border | size(WIDTH, EQUAL, 36);

    Element main_panel;
    if (selected == 0) {
      main_panel = vbox({
          text("Runtime Configuration") | bold,
          separator(),
          text("APP_ENV      : " + cfg.app_env),
          text("LOG_LEVEL    : " + cfg.log_level),
          text("API_BASE_URL : " + cfg.api_base_url),
      });
    } else if (selected == 1) {
      main_panel = vbox({
          text("Example Service") | bold,
          separator(),
          text("Non-interactive CLI: ftxuicli example --json --yes"),
          text("Press 'Exit TUI' or 'q' to return to shell."),
      });
    } else {
      main_panel = vbox({
          text("Exit") | bold,
          separator(),
          text("Press Enter on 'Exit TUI' or 'q' to quit."),
      });
    }

    auto body = hbox({
                    sidebar,
                    main_panel | border | flex,
                }) |
                flex;

    return vbox({header, body});
  });

  auto app = CatchEvent(renderer, [&](Event event) {
    if (event == Event::Character('q') || event == Event::Escape) {
      screen.ExitLoopClosure()();
      return true;
    }
    return false;
  });

  screen.Loop(app);
  return 0;
}

}  // namespace ftxuicli::commands::tui
