# SmartSolar · ESP32 Solar Power Monitor

[![ESP32 firmware](https://github.com/GouravXcurse/Smart-Solar-Monitor/actions/workflows/firmware.yml/badge.svg)](https://github.com/GouravXcurse/Smart-Solar-Monitor/actions/workflows/firmware.yml)

A local energy dashboard for comparing solar input with load consumption. An ESP32 reads two INA219 meters on separate I²C buses, drives a 16×2 LCD and serves a browser dashboard over Wi-Fi. The dashboard runs without a cloud account.

**[Interactive portfolio model](https://gouravxcurse-portfolio.vercel.app/projects/smart-solar-monitor)** · [Dashboard preview](preview.html) · [Firmware](SmartSolar/SmartSolar.ino) · [HTTP API](#http-api)

![SmartSolar dashboard showing simulated power flow, solar generation, load demand and estimated battery reserve](docs/dashboard.png)

*The screenshot shows sample data from the offline preview. The portfolio model is a separate simulation.*

## Quick start

Download [preview.html](https://github.com/GouravXcurse/Smart-Solar-Monitor/raw/refs/heads/main/preview.html), open the downloaded file in a modern browser and press **Enter** on the opening screen. Try the 3D view, switch themes or export a CSV. The preview generates sample readings locally. It never connects to a device.

To work with the source, clone the repository and regenerate the preview with Python 3.

```sh
git clone https://github.com/GouravXcurse/Smart-Solar-Monitor.git
cd Smart-Solar-Monitor
python tools/preview.py
```

## How it works

```mermaid
flowchart LR
    S[Panel INA219] -->|I2C 0| E[ESP32]
    L[Load INA219] -->|I2C 1| E
    A[Battery and charger voltage inputs] -->|ADC| E
    D[DHT11] --> E
    E --> LCD[16 x 2 LCD]
    E --> H[300 sample history]
    E --> N[Energy ledger in NVS]
    H --> W[Local HTTP server]
    N --> W
    W --> B[Browser dashboard and CSV]
```

- **Power and energy** — The firmware samples both meters once a second. It integrates consecutive power readings using the trapezoidal rule and skips intervals longer than 2.5 seconds.
- **History** — The latest 300 samples stay in RAM. The firmware saves cumulative and daily energy totals to nonvolatile storage at five-minute intervals when they change.
- **Daily reports** — The browser supplies the clock. Daily summaries use IST (UTC+05:30). Energy recorded before clock synchronization is tracked separately.
- **Battery estimates** — State of charge comes from a voltage curve. Backup time uses configured capacity, reserve and load power. These are estimates. The controller does not measure charge current at the cell or control the charger.

## Firmware configuration

| Interface | Firmware defaults |
| --- | --- |
| Solar INA219 | SDA 21, SCL 22, address `0x40` |
| Load INA219 | SDA 32, SCL 33, address `0x41` with `0x40` fallback |
| LCD backpack | Primary I²C bus, address `0x27` |
| DHT11 | GPIO 27, sampled every 2.5 seconds |
| Battery and charger measurements | ADC inputs GPIO 34 and 35 |
| Serial monitor | 115200 baud |

This table describes the software configuration. It is not a wiring schematic. The board, voltage scaling, shunt values and battery model require independent verification before use.

1. Install Arduino IDE 2 with the Espressif ESP32 board package, **DHT sensor library** by Adafruit and **Adafruit Unified Sensor**. The firmware accesses the INA219 and LCD directly over Wire.
2. Copy [secrets.h.example](SmartSolar/secrets.h.example) to `SmartSolar/secrets.h`. Set a unique access-point password of 8–63 bytes. Leave the router settings blank for AP-only operation. Keep the local header out of Git.
3. Open `SmartSolar/SmartSolar.ino`, select the matching ESP32 board and verify the sketch. The generic ESP32 Dev Module build command is shown below.
4. After loading the firmware on a compatible, independently verified setup, join the **SmartSolar** network and open the access-point IP printed in the serial monitor over HTTP.

```sh
arduino-cli compile --fqbn esp32:esp32:esp32 SmartSolar
```

The device serves unauthenticated HTTP on its local network. Use a trusted, isolated network. The dashboard and clock endpoint are unsuitable for public internet exposure.

## HTTP API

| Method | Path | Response |
| --- | --- | --- |
| GET | `/` | Embedded dashboard |
| GET | `/api` | Current readings, sensor health, energy totals and daily records |
| GET | `/history` | Array of `[uptime_seconds, solar_watts, load_watts]` samples |
| GET | `/csv` | Recent telemetry as CSV |
| GET | `/daily.csv` | Daily energy and undated totals as CSV |
| POST | `/clock` | Form field `epoch` in Unix seconds |

## Dashboard development

Edit [dashboard/index.html](dashboard/index.html), then regenerate the embedded firmware header and standalone preview. Both scripts use only the Python standard library.

```sh
python tools/embed_dashboard.py
python tools/preview.py
```

The ESP32 serves the generated `SmartSolar/dashboard.h` from flash. The standalone preview substitutes a local sample data provider for device requests.

## Verification

The offline dashboard was checked in Chrome at 1440 px and 390 px. Sample readings rendered, the daily table populated seven rows and the live CSV button downloaded a file. Physical hardware, sensor calibration and electrical performance have not been verified here.

### ESP32 firmware

[Verified build log](https://github.com/GouravXcurse/Smart-Solar-Monitor/actions/runs/52073505502) · [Latest build](https://github.com/GouravXcurse/Smart-Solar-Monitor/actions/workflows/firmware.yml)

GitHub Actions compiled the sketch for `esp32:esp32:esp32` (ESP32 Dev Module) on Linux with Arduino-ESP32 4.0.0 and a temporary access-point password. The build also regenerated the dashboard header and confirmed that it matched the committed copy byte for byte.

| Build metric | Used | Available after build |
| --- | ---: | ---: |
| Application partition | 1,230,226 bytes (93%) | 80,494 bytes |
| Global variables in RAM | 70,396 bytes (21%) | 257,284 bytes |

These figures apply to the linked build and its partition layout. The application partition has about 79 KiB of headroom. Check the build report when expanding the embedded dashboard. Runtime heap usage and sensor behavior require separate tests on a board.
