# Router watchdog v2

Code: `src/watchdog_v2/main.cpp`, PlatformIO env `watchdog_ClaudioBisio`.
The original firmware (`src/main.cpp`, env `nodemcu_Mara`) is untouched.

## Behaviour
- Checks `http://clients3.google.com/generate_204` every 5 s (OK only on HTTP 204).
- No Wi-Fi counts as "internet down".
- Down for 30 s → relay opens COM-NC for 15 s (router off), then closes it.
- Waits 5 min for the router to boot, then checks again.
- After 2 power cycles without recovery → 1 h pause, then a new cycle of 2.
- Internet back → counters reset.

## Setup
- Copy `include/secrets.h.example` to `include/secrets.h` (git-ignored) and set
  `WIFI_SSID` / `WIFI_PASSWORD`.
- Flash: `ENV=watchdog_ClaudioBisio scripts/flash.sh [port]`.
- Quick bench test: temporarily lower `BOOT_WAIT` and `LONG_PAUSE`.

## Wiring
- Relay IN → D1 (GPIO5), low-level trigger; router power through COM-NC.
- Some 5 V relay modules don't fully release with a 3.3 V HIGH: check the relay
  LED is off at rest.
