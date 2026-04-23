# Trondulum

A double pendulum physics simulation for ESP32-based LED matrix displays.
https://www.youtube.com/watch?v=6Xyopiao5wM
## Supported Hardware

- Tidbyt Gen 1 & Gen 2
- Tronbyt S3 (64x32) & S3 Wide (128x32)
- Pixoticker
- MatrixPortal S3

## Building

This project uses [ESP-IDF][1]. After sourcing ESP-IDF:

```bash
# Build for specific hardware
make tidbyt-gen1
make tidbyt-gen2
make tronbyt-s3
make tronbyt-s3-wide
make pixoticker
make matrixportal-s3
make matrixportal-s3-waveshare
```

To flash and monitor:

```bash
make flash
make monitor
```

## Configuration

WiFi is optional. The device works standalone without network connectivity. You only need to configure WiFi if you want to adjust settings remotely without connecting to the captive config portal.

### WiFi Setup

On first boot, the device will start an AP mode hotspot. Connect to `Trondulum-Config` and navigate to http://10.10.0.1 to configure WiFi credentials.

### Web Portal Settings

The firmware includes a web portal for configuring simulation parameters:

| Setting | Description |
| :--- | :--- |
| **SSID** | WiFi network name |
| **Password** | WiFi password |
| **Speed** | Simulation speed multiplier |
| **Arm 1 Length** | Length of first pendulum arm |
| **Arm 2 Length** | Length of second pendulum arm |
| **Trail Length** | Number of trail segments to draw |
| **Trail Color Cycle** | Cycle trail colors over time |
| **Arm Evolution** | Slowly evolve arm lengths |
| **Arm Evolution Speed** | How fast arms evolve |
| **Randomize on Boot** | Randomize initial conditions on restart |
| **Brightness** | Display brightness (0-255) |

### Advanced Settings

Additional settings accessible via NVS (build-time defaults in `idf.py menuconfig`):

| Setting | NVS Key | Description |
| :--- | :--- | :--- |
| **Syslog Address** | `syslog_addr` | Remote Syslog server (`host:port`) |
| **SNTP Server** | `sntp_server` | NTP server for time sync |
| **AP Mode** | `ap_mode` | Enable fallback config portal |
| **WiFi Power Save** | `wifi_ps` | Power mode (0: None, 1: Min, 2: Max) |
| **Prefer IPv6** | `prefer_ipv6` | Prefer IPv6 over IPv4 |

## Troubleshooting

### Device not connecting to WiFi

1. Hold the config button for 3+ seconds to reset WiFi and enter AP mode
2. Connect to `Trondulum-Config` and reconfigure


[1]: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/index.html
