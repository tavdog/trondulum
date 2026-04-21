# AGENTS.md - Trondulum Development Guide

This document provides guidance for AI agents working on the Trondulum codebase.

## Project Overview

Trondulum is a double pendulum simulation display firmware for ESP32-based devices ( Tidbyt, Tronbyt S3, Pixoticker, MatrixPortal S3). It simulates a double pendulum physics system and renders it on HUB75 LED matrix displays. Originally based on Tronbyt but now a separate project.

## Technology Stack

- **Framework**: ESP-IDF (Espressif IoT Development Framework)
- **Languages**: C (main application) and C++ (physics simulation)
- **Display**: HUB75 LED matrix via ESP32-HUB75-MatrixPanel-I2S-DMA library

## Build Commands

```bash
# Prerequisites: ESP-IDF must be installed and sourced
# Source ESP-IDF: . $IDF_PATH/export.sh

# Build for specific hardware targets
make tidbyt-gen1              # Tidbyt Gen 1
make tidbyt-gen1_swap         # Tidbyt Gen 1 (swap colors)
make tidbyt-gen2              # Tidbyt Gen 2
make tronbyt-s3               # Tronbyt S3 (64x32)
make tronbyt-s3-wide          # Tronbyt S3 Wide (128x32)
make pixoticker               # Pixoticker
make matrixportal-s3          # MatrixPortal S3
make matrixportal-s3-waveshare # MatrixPortal S3 with Waveshare panel

# Generic commands
make all          # Build for currently configured board
make clean        # Clean build directory
make fullclean    # Delete build directory and sdkconfig
make flash        # Flash firmware to device
make monitor      # Monitor serial output
make menuconfig   # Open ESP-IDF configuration menu

# Direct ESP-IDF commands (after sourcing ESP-IDF)
idf.py build
idf.py -D SDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig.defaults.<target>" set-target <chip>
idf.py flash
idf.py monitor
```

## Testing

There is no automated test suite. The `test/` directory exists for PlatformIO but is not actively used. To test manually:

```bash
# Flash and monitor
make <target> && make flash && make monitor
```

## Code Style Guidelines

### General Style

- **Base style**: Google C++ style (per `.clang-format`)
- **Language**: Mix of C (`.c`) and C++ (`.cpp`). Use C++ for new physics/math code, C for ESP-IDF integration
- **No trailing whitespace**
- **Use tabs for indentation** (matches ESP-IDF default)

### Formatting

Run `clang-format` before committing C/C++ files:

```bash
clang-format -i --style=Google <file>
```

### Imports

- System/ESP-IDF headers: `<esp_log.h>`, `<freertos/FreeRTOS.h>`
- Local project headers: `"display.h"`, `"double_pendulum.h"` (no path prefix)
- Order: standard library → ESP-IDF → local project → local private

Example (main.c):
```c
#include <cJSON.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>

#include "display.h"
#include "double_pendulum.h"
```

### Naming Conventions

- **Files**: lowercase with underscores: `double_pendulum.cpp`, `wifi.c`
- **Functions**: snake_case: `dp_run()`, `wifi_initialize()`
- **Constants/Macros**: SCREAMING_SNAKE_CASE: `DISPLAY_WIDTH`, `MAX_RECONNECT_ATTEMPTS`
- **Globals**: snake_case with `s_` prefix: `s_wifi_event_group`, `s_config_callback`
- **Tags/Log**: const char* with module name: `static const char* TAG = "wifi";`

### Types

- Use fixed-width integers: `int32_t`, `uint8_t`, `size_t`
- Use `esp_err_t` for ESP-IDF function returns
- Use `bool` for booleans (C99)
- Use `float` for physics calculations (C++), `double` for math library functions

### Error Handling

- Always check `ESP_ERROR_CHECK()` for ESP-IDF initialization failures
- Log errors with `ESP_LOGE(TAG, "message: %s", esp_err_to_name(err))`
- Use `ESP_LOGW()` for recoverable warnings
- Use `ESP_LOGI()` for startup/info messages
- Use `ESP_LOGD()` for debug/verbose output

### Memory Management

- Use `heap_caps_malloc()` with `MALLOC_CAP_SPIRAM` for large buffers
- Always `free()` or `vTaskDelete(NULL)` in task cleanup paths
- Check for NULL after allocations

### FreeRTOS Specific

- Use `vTaskDelay(pdMS_TO_TICKS(ms))` for delays
- Task functions must end with `vTaskDelete(NULL)`
- Use `xEventGroupCreate()` for synchronization
- Stack size in words (not bytes): `8192` = 8KB stack

### Configuration

- Use `sdkconfig` and `sdkconfig.defaults.*` for compile-time settings
- Access config values via `CONFIG_*` macros (e.g., `CONFIG_BUTTON_PIN`)
- Use NVS (`nvs_settings.h`) for runtime-persistent user settings

## Key Source Files

| File | Purpose |
|------|---------|
| `main/main.c` | Application entry, WiFi setup |
| `main/double_pendulum.cpp` | Physics simulation and rendering |
| `main/display.h` | HUB75 matrix display interface |
| `main/wifi.c` | WiFi connectivity |
| `main/nvs_settings.c` | Non-volatile storage for user settings |
| `main/gfx.c` | Graphics/WebP handling |
| `Makefile` | Build targets for each supported board |

## Common Development Tasks

### Adding a new setting

1. Add to `main/nvs_settings.h` (key name constant)
2. Implement getter/setter in `main/nvs_settings.c`
3. Add default in appropriate `sdkconfig.defaults.*`
4. Optionally update other files that read settings

### Adding a new board target

1. Create `sdkconfig.defaults.<target>` file
2. Add target to `Makefile`
3. Add to matrix in `.github/workflows/main.yml`
4. Test build with `make <target>`

### Modifying physics

Edit `main/double_pendulum.cpp`:
- `dp::advance()` function handles physics integration
- Display rendering in `dp_run()` loop
- Adjust `TRAIL_LENGTH_MAX` for longer trails

## CI/CD

GitHub Actions (`.github/workflows/main.yml`) builds all targets on every push/PR. Artifacts are uploaded for each target. Releases are created from git tags matching `v*`.

## Useful Commands

```bash
# Full build cycle
make <target> && make flash && make monitor

# View logs
idf.py monitor | grep -E "E|W|I"

# Erase flash before flashing
idf.py erase_flash flash
```