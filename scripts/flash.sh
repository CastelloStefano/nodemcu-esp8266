#!/usr/bin/env bash
# Build, upload and open the serial monitor. Usage: scripts/flash.sh [port]
set -euo pipefail
cd "$(dirname "$0")/.."
PIO="${PIO:-$HOME/.platformio/penv/bin/pio}"
PORT_ARGS=()
[[ $# -ge 1 ]] && PORT_ARGS=(--upload-port "$1")
"$PIO" run -t upload "${PORT_ARGS[@]}"
"$PIO" device monitor ${1:+--port "$1"}
