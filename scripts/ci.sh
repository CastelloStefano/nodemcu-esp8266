#!/usr/bin/env bash
# Local CI: build firmware. Usage: scripts/ci.sh
set -euo pipefail
cd "$(dirname "$0")/.."
PIO="${PIO:-$HOME/.platformio/penv/bin/pio}"
"$PIO" run
echo "CI OK"
