cmake_minimum_required(VERSION 3.24)

project(
  ftxui_template
  VERSION 1.0.0
  DESCRIPTION "Production-ready FTXUI C++20 TUI/CLI template"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

FetchContent_Declare(
  ftxui
  URL https://github.com/ArthurSonzogni/FTXUI/archive/refs/tags/v7.0.3.tar.gz)

set(FTXUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(FTXUI_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(FTXUI_BUILD_DOCS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(ftxui)

add_executable(
  ftxuicli
  src/main.cpp
  src/config/env.cpp
  src/lib/config_loader.cpp
  src/lib/fs.cpp
  src/lib/printer.cpp
  src/lib/prompt.cpp
  src/commands/example/example_schemas.cpp
  src/commands/example/example_service.cpp
  src/commands/example/example_command.cpp
  src/commands/tui/tui_command.cpp
  src/commands/completion/completion_command.cpp)

target_include_directories(ftxuicli PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(ftxuicli PRIVATE FTXUICLI_VERSION="${PROJECT_VERSION}")
target_link_libraries(ftxuicli PRIVATE ftxui::screen ftxui::dom ftxui::component)

if(MSVC)
  target_compile_options(ftxuicli PRIVATE /W4 /WX /permissive-)
else()
  target_compile_options(ftxuicli PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

if(MINGW)
  target_link_options(ftxuicli PRIVATE -static)
endif()

install(TARGETS ftxuicli RUNTIME DESTINATION bin)

enable_testing()

add_test(NAME help_flag COMMAND ftxuicli --help)
add_test(NAME version_flag COMMAND ftxuicli --version)
add_test(NAME example_json COMMAND ftxuicli example --json --yes)
set_tests_properties(
  example_json
  PROPERTIES PASS_REGULAR_EXPRESSION "\"status\"[ \t]*:[ \t]*\"ok\"")

add_test(NAME example_no_color COMMAND ${CMAKE_COMMAND} -E env NO_COLOR=1 $<TARGET_FILE:ftxuicli> example --yes)
add_test(NAME completion_bash COMMAND ftxuicli completion bash)
add_test(NAME invalid_flag COMMAND ftxuicli --invalid-flag)
set_tests_properties(invalid_flag PROPERTIES WILL_FAIL TRUE)
