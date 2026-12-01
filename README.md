# ftxui_template (`ftxuicli`)

Template TUI/CLI C++20 chuẩn Production-ready sử dụng **FTXUI**, tách bạch hoàn toàn chế độ Full-Screen TUI tương tác và chế độ Non-Interactive/CI (`--help`, `--version`, `--json`, `--yes`, `--no-input`), tối ưu cho cả Solo lẫn Team.

## Tech Stack

| Thành phần         | Phiên bản / Chuẩn                          | Ghi chú                                                          |
| ------------------ | ------------------------------------------ | ---------------------------------------------------------------- |
| Ngôn ngữ           | C++20                                      | `-Wall -Wextra -Wpedantic -Werror`                               |
| TUI Framework      | `FTXUI` `v7.0.3`                           | FetchContent (`ftxui::screen`, `ftxui::dom`, `ftxui::component`) |
| Build System       | `CMake` `>= 3.24` + `Ninja`                | `CMakePresets.json` + `CTest`                                    |
| Formatter / Linter | `clang-format`, `clang-tidy`, `Prettier`   | Kiểm tra tự động qua `npm run lint`                              |
| Git Hooks          | `Husky` `v9+`, `lint-staged`, `Commitlint` | Chuẩn Conventional Commits                                       |

## Yêu cầu hệ thống

- CMake `>= 3.24`, Ninja, trình biên dịch hỗ trợ C++20 (`g++ >= 12`, `clang++ >= 15`, hoặc MSVC 2022)
- `clang-format`, `clang-tidy`
- Node.js `v22` (`.nvmrc`) & `npm`

## Quick Start

```bash
cp .env.example .env
npm install
npm run build
npm run test
```

### Cài đặt Global Command (`ftxuicli`)

**Windows (PowerShell):**

```powershell
./scripts/install.ps1
ftxuicli --help
```

**Linux / macOS:**

```bash
./scripts/install.sh
ftxuicli --help
```

## Commands & Flags

| Lệnh / Cờ                                                        | Mô tả                                                                 |
| ---------------------------------------------------------------- | --------------------------------------------------------------------- |
| `ftxuicli --help`                                                | Hiển thị hướng dẫn sử dụng (thoát ngay, không mở TUI)                 |
| `ftxuicli --version`                                             | Hiển thị phiên bản động từ `CMakeLists.txt` (`1.0.0`)                 |
| `ftxuicli tui`                                                   | Khởi chạy giao diện Full-Screen TUI (`ScreenInteractive::Fullscreen`) |
| `ftxuicli --json`                                                | Xuất kết quả JSON thuần ra `stdout` (không mã màu ANSI)               |
| `ftxuicli -v, --verbose`                                         | Bật log chi tiết ra `stderr`                                          |
| `ftxuicli -q, --quiet`                                           | Ẩn thông báo trạng thái không phải lỗi trên `stderr`                  |
| `ftxuicli --config <file>`                                       | Nạp file cấu hình cục bộ (`.ftxuiclirc`, `config.toml`)               |
| `ftxuicli example [-n name] [-c count] [-y\|--yes] [--no-input]` | Chạy lệnh mẫu ở chế độ non-interactive/CI                             |
| `ftxuicli completion <bash\|zsh\|fish\|powershell>`              | Sinh script autocomplete cho shell tương ứng                          |

## Ví dụ sử dụng

```bash
# Mở Full-Screen TUI Dashboard
ftxuicli tui

# Xuất JSON thuần qua Unix pipe (CI / Scripting)
ftxuicli example --name alice --count 2 --json | jq

# Chạy ở chế độ không màu (CI / POSIX)
NO_COLOR=1 ftxuicli example --yes
```

## Biến môi trường (`.env`) & Thứ tự ưu tiên Config

Thứ tự ưu tiên cấu hình (từ cao xuống thấp):

`CLI Flags (--flag) > OS Env > .env > Local config (.ftxuiclirc / config.toml) > Defaults`

| Biến           | Giá trị hợp lệ                             | Mặc định                    |
| -------------- | ------------------------------------------ | --------------------------- |
| `APP_ENV`      | `development`, `staging`, `production`     | `development`               |
| `LOG_LEVEL`    | `debug`, `info`, `warn`, `error`           | `info`                      |
| `API_BASE_URL` | URL bắt đầu bằng `http://` hoặc `https://` | `http://localhost:3000/api` |

## Cấu trúc thư mục

```text
ftxui_template/
├── .github/pull_request_template.md
├── .husky/
├── .vscode/
├── scripts/
│   ├── install.ps1
│   └── install.sh
├── src/
│   ├── commands/
│   │   ├── completion/
│   │   ├── example/
│   │   └── tui/
│   ├── config/
│   ├── lib/
│   └── main.cpp
├── .clang-format
├── .clang-tidy
├── .env.example
├── .gitignore
├── .nvmrc
├── AGENTS.md
├── CLAUDE.md
├── CMakeLists.txt
├── CMakePresets.json
├── package.json
└── README.md
```

## Scripts

- `npm run dev`: Build và chạy `ftxuicli`
- `npm run build`: Configure + build Release qua `CMakePresets.json`
- `npm run start`: Chạy binary `./build/ftxuicli`
- `npm run type-check`: Kiểm tra biên dịch C++20 (`-Wall -Wextra -Wpedantic -Werror`)
- `npm run lint`: Kiểm tra format (`clang-format --dry-run --Werror` & `prettier --check`)
- `npm run format`: Tự động format code C++, JSON, Markdown
- `npm run test`: Chạy `ctest --preset default --output-on-failure`

## Quy ước Commit (Conventional Commits)

Mọi commit message được kiểm tra bởi `commitlint`:

- `feat: ...` — Tính năng mới
- `fix: ...` — Sửa lỗi
- `chore: ...` — Cấu hình, tooling, dependencies
- `docs: ...` — Cập nhật tài liệu
- `refactor: ...` — Tái cấu trúc code
- `test: ...` — Thêm hoặc sửa test
