# AGENTS.md — Quy chuẩn kiến trúc FTXUI (C++20)

- **Framework**: Sử dụng `FTXUI` (`ftxui::ScreenInteractive::Fullscreen()`, `ftxui::Component`, `hbox`, `vbox`, pipe decorators `| border`).
- **Tách biệt Non-Interactive & TUI**: Các cờ `--help`, `--version`, `--json`, `--yes`, `--no-input` và lệnh `example`, `completion` phải chạy thẳng ở chế độ non-interactive và thoát ngay mã `0` (hoặc `2` nếu sai tham số), **tuyệt đối không** mở TUI loop gây treo CI/automated test.
- **Thin Entry**: `src/main.cpp` chỉ parse global flags, bắt `SIGINT` (exit `130`), xử lý lỗi toàn cục và điều hướng xuống `commands/`.
- **Cô lập Command**: Mỗi lệnh đặt trong `src/commands/<name>/` gồm `<name>_command`, `<name>_schemas` (validate fail-fast), `<name>_service` (logic thuần).
- **Cấm Exit trong Service**: Tuyệt đối không gọi `std::exit()` trong `src/commands/*/.*_service.*` hoặc `src/lib/*`.
- **Tách `stdout` và `stderr`**: Dữ liệu chính (`--json`, output bảng, completion script) xuất ra `stdout`; log, cảnh báo, lỗi xuất ra `stderr`.
- **CI & No-Color**: Tôn trọng `NO_COLOR=1`, `CI=true`, `--json` (không mã màu ANSI), `--yes` / `--no-input`.
- **POSIX Exit Codes**: `0` thành công, `1` lỗi runtime, `2` sai cú pháp/validate input, `130` Ctrl+C (`SIGINT`).
- **Config Precedence**: `CLI Flags > OS Env > .env > Local config (.ftxuiclirc / config.toml) > Defaults`, validate fail-fast trong `src/config/env.*`.
- **Quality Gates**: Trước khi commit phải pass `npm run format`, `npm run lint`, `npm run type-check`, `npm run build`, `npm run test` (CTest) và Conventional Commits.
