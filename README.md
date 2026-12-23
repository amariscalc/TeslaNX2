# TeslaNX2

**A native digital instrument cluster for Tesla vehicles on Nintendo Switch 2.**

[![Status](https://img.shields.io/badge/status-experimental-orange)](https://github.com/amariscalc/TeslaNX2)
[![Version](https://img.shields.io/badge/version-0.0.6--alpha-21b8aa)](https://github.com/amariscalc/TeslaNX2)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)

TeslaNX2 aims to turn Nintendo Switch 2 into an auxiliary, driver-focused instrument display for Tesla vehicles, with a premium dashboard, native rendering and eventually local, authenticated vehicle telemetry.

> **Early development:** The dashboard currently displays simulated data. Manual BLE discovery is experimental. There is no pairing or live telemetry. Do not use this prototype while driving.

## Performance dashboard

Designed for the Switch 2's 16:9 display, with a dark background, high-contrast typography and turquoise accents.

| Feature | Status |
| --- | --- |
| Native NRO and SDL2 rendering | Initial prototype tested on hardware |
| Performance theme and modern typography | Visually checked on hardware |
| Animated simulated speed | Implemented |
| PRND, battery, range, power and trip indicators | Simulated |
| Pure and Cyber themes | Planned |
| Local Bluetooth LE connection | Research planned |
| Authorized read-only Tesla telemetry | Planned |
| Stale-data detection and reconnection | Planned |

## Architecture

```mermaid
flowchart LR
    A[Tesla vehicle] -. Planned authenticated BLE .-> B[Telemetry provider]
    S[Simulation provider] --> C[Dashboard renderer]
    B -. Planned .-> C
    C --> D[Nintendo Switch 2 display]
```

The current prototype uses a simulation provider embedded in the renderer. The future telemetry layer will be separated from the UI so that connectivity and rendering can be tested independently.

The preferred transport is local BLE, using Tesla's published protocol and authorized vehicle pairing. Availability and update frequency of driving data must be verified on actual vehicles. No cloud-free or hardware-free compatibility is guaranteed yet.

## Build from source

### Requirements

- Docker
- A working `ounce-devkit` Docker image with libounce, SDL2 and SDL2_ttf
- A compatible Nintendo Switch 2 homebrew environment
- A redistributable TrueType font (the build script attempts to locate one automatically)

```bash
git clone https://github.com/amariscalc/TeslaNX2.git
cd TeslaNX2
bash switch2.sh
```

The build produces:

```text
dist/switch/TeslaNX2/TeslaNX2.nro
```

If no font is found, place a suitably licensed font at `romfs/fonts/dashboard.ttf` and rerun the build. Retain the font's license when redistributing a build.

### Installation

Copy the generated `dist/switch/TeslaNX2/` directory into the `switch/` directory of your microSD card and launch TeslaNX2 from your existing homebrew launcher.

### Controls

| Input | Action |
| --- | --- |
| D-pad Up | Increase simulated speed |
| D-pad Down | Decrease simulated speed |
| X | Toggle BLE diagnostics |
| Y | Cycle filters while idle |
| A / B | Start a 30-second test / cancel |
| + | Exit |

### Compare BLE filters

With the car parked, press X and A. Wait for Complete, then use Y and A for each remaining row. Switching screens cancels the active scan. Each run replaces only the selected row.

The two Smart Device trials pass the experimental 16-bit value 1122 in opposite byte orders. The two General trials use system filter IDs 0001 and FFFF. Neither general filter is known to be unrestricted. The [Tesla SDK](https://github.com/teslamotors/vehicle-command/blob/main/pkg/connector/ble/ble.go) matches an advertised local name before discovering the vehicle service. A filter hit alone cannot identify a car.

Reads count requests, events count signals and rows sum returned entries including repeats. Zero rows can mean filtering. The SDK leaves the result layout, address and RSSI undocumented. The append-only log at `sdmc:/switch/TeslaNX2/ble.log` records stages, codes and totals without device identifiers.

### 0.0.6: nRF Connect lab advertiser

Configure your own nRF Connect advertiser with the complete local name `TeslaNX2-Test` and test service UUID `0x1122`. Select **Smart 1122 (22 11)** and start the scan. The new panel shows the number of exact complete-name byte-pattern hits and the last hit time in milliseconds. Toggle your advertiser off and on to compare results. The scan filters, timing and service lifecycle are unchanged.

The SDK's opaque result structure may omit or transform the advertising payload. A received row without the exact name marker is therefore not a failure of scanning. A marker hit is not authenticated device identification, and repeated hits are not distinct devices. No raw device addresses, RSSI, arbitrary payload dumps, pairing, connections or commands are added. The log adds `test_matches` and `test_last_ms` per read. Hardware validation of this panel is pending. A stop result is independent of the preceding read result.

Run the host tests with `g++ -std=c++20 tests/ble_test.cpp -o /tmp/teslanx2-test && /tmp/teslanx2-test`. These use simulated services.

## Project layout

```text
TeslaNX2/
├── src/main.cpp       # Dashboard prototype
├── Makefile           # Switch 2 build configuration
├── switch2.sh         # Docker build script
├── romfs/             # Generated runtime assets
└── dist/              # Generated NRO distribution
```

## Roadmap

- [x] Initial native graphics prototype
- [x] Performance dashboard implementation
- [ ] Validate updated graphics and exit behavior on hardware
- [ ] Add Pure and Cyber themes
- [x] Add manual BLE diagnostics and host tests
- [ ] Validate Smart Device scanning on hardware
- [ ] Implement authorized read-only vehicle pairing
- [ ] Validate speed, gear, battery and power availability and latency
- [ ] Implement explicit disconnected and stale-data states
- [ ] Publish tested builds and compatibility documentation

## Safety and privacy

TeslaNX2 is intended as supplementary instrumentation, never a replacement for the official vehicle display. Test while parked. Any future live mode must clearly indicate missing or stale data. Mounting must not obstruct visibility, controls or airbags. Vehicle credentials, private keys and identifiers must not be committed to this repository.

## Contributing

Issues and pull requests are welcome. For hardware reports, include console firmware, SDK version, build commit and reproducible steps. For vehicle compatibility reports, omit VINs, credentials and other private information.

## References

- [Tesla Vehicle Command SDK](https://github.com/teslamotors/vehicle-command)
- [Tesla Fleet Telemetry](https://github.com/teslamotors/fleet-telemetry)

## License

MIT — see [LICENSE](LICENSE). Third-party libraries and assets retain their respective licenses.

TeslaNX2 is an independent community project and is not affiliated with or endorsed by Tesla or Nintendo.
