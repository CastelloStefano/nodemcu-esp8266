#!/usr/bin/env bash
# Build, upload and open the serial monitor.
# Usage: [ENV=watchdog_ClaudioBisio] scripts/flash.sh [port]   (default ENV=nodemcu_Mara)
set -euo pipefail
cd "$(dirname "$0")/.."
PIO="${PIO:-$HOME/.platformio/penv/bin/pio}"
PORT_ARGS=()
[[ $# -ge 1 ]] && PORT_ARGS=(--upload-port "$1")
"$PIO" run -e "${ENV:-nodemcu_Mara}" -t upload ${PORT_ARGS[@]+"${PORT_ARGS[@]}"}
"$PIO" device monitor ${1:+--port "$1"}
