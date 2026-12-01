# NodeMCU v2 (ESP-12E) notes

- PlatformIO env: `nodemcu_Mara`, Arduino framework, 4 MB flash.
- `pio` is not on PATH: use `~/.platformio/penv/bin/pio`.
- USB-serial chip: CH340 or CP2102; macOS has built-in drivers.
  Port appears as `/dev/cu.usbserial-*` or `/dev/cu.wchusbserial*`.
- Onboard LED: GPIO2 (D4), active LOW.
- Boot-strap pins: avoid pulling D3 (GPIO0), D4 (GPIO2) low or D8 (GPIO15) high at boot.
- ADC: A0 only, 0–1 V on the chip (NodeMCU divider gives 0–3.3 V).
- Upload fails? Lower `upload_speed` to 115200 or hold FLASH while plugging in.
