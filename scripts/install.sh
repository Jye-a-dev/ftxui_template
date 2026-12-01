#!/usr/bin/env bash
set -euo pipefail
PREFIX="${HOME}/.local"
cmake --preset default
cmake --build --preset default
cmake --install build --prefix "${PREFIX}"
echo "Installed ftxuicli to ${PREFIX}/bin"
