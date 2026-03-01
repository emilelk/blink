# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an ESP-IDF project demonstrating LED blinking on ESP32 family chips. It supports both regular GPIO LEDs and addressable LED strips (WS2812 via RMT or SPI). The project is built using the Espressif IoT Development Framework (ESP-IDF).

## Build & Flash Commands

All commands require `IDF_PATH` to be set and the ESP-IDF environment to be activated (e.g., `. $IDF_PATH/export.sh`).

```bash
# Set target chip (required before first build)
idf.py set-target <chip_name>   # e.g., esp32c3, esp32s3, esp32

# Build
idf.py build

# Flash and monitor
idf.py -p PORT flash monitor    # Replace PORT with your serial port (e.g., COM3 or /dev/ttyUSB0)

# Open configuration menu (to change LED type, GPIO, blink period)
idf.py menuconfig

# Run hardware tests (requires connected device and pytest-embedded)
pytest pytest_blink.py
```

## Architecture & Configuration

**LED type is selected at compile time** via Kconfig (`idf.py menuconfig` → `Example Configuration`):
- `CONFIG_BLINK_LED_GPIO` — regular GPIO LED (default, GPIO 8)
- `CONFIG_BLINK_LED_STRIP` — addressable LED strip (WS2812); requires choosing RMT or SPI backend

The `sdkconfig.defaults` file applies to all targets. Per-target overrides (e.g., `sdkconfig.defaults.esp32c3`) set the LED type appropriate for each board's on-board LED.

**Key source files:**
- `main/blink_example_main.c` — `app_main()` entry point; `configure_led()` and `blink_led()` are conditionally compiled based on Kconfig
- `main/beepboop.c` — standalone C file registered as a component source (currently a simple float input/print program, not connected to the blink logic)
- `main/Kconfig.projbuild` — defines `BLINK_LED`, `BLINK_LED_STRIP_BACKEND`, `BLINK_GPIO`, and `BLINK_PERIOD` config options
- `managed_components/espressif__led_strip/` — auto-managed LED strip driver (do not edit; re-fetched by the component manager)

**Managed component:** `espressif/led_strip ^3.0.0` is declared in `main/idf_component.yml` and locked in `dependencies.lock`. Running `idf.py build` will fetch it automatically if missing.

## LED Strip API (when `CONFIG_BLINK_LED_STRIP`)

```c
led_strip_set_pixel(led_strip, pixel_index, red, green, blue);  // 0–255 each
led_strip_refresh(led_strip);   // push data to strip
led_strip_clear(led_strip);     // turn all off
```

## Blink Timing

The current blink delay is hardcoded to `vTaskDelay(pdMS_TO_TICKS(100))` (100 ms) in `app_main`, not using `CONFIG_BLINK_PERIOD`. The Kconfig `BLINK_PERIOD` option exists but is not yet wired up.





## Development Container

A `.devcontainer/` setup is provided for VS Code with the ESP-IDF extension and QEMU support. The container runs `--privileged` to allow serial port access.
