# TeslaNX2

**A native digital instrument cluster for Tesla vehicles on Nintendo Switch 2.**

[![Status](https://img.shields.io/badge/status-experimental-orange)](https://github.com/amariscalc/TeslaNX2)
[![Version](https://img.shields.io/badge/version-0.0.2--alpha-21b8aa)](https://github.com/amariscalc/TeslaNX2)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)

TeslaNX2 aims to turn Nintendo Switch 2 into an auxiliary, driver-focused instrument display for Tesla vehicles, with a premium dashboard, native rendering and eventually local, authenticated vehicle telemetry.

> **Early development:** The dashboard currently displays simulated data. Bluetooth connectivity and live vehicle telemetry are not implemented. Do not use this prototype while driving.

## Performance dashboard

Designed for the Switch 2's 16:9 display, with a dark background, high-contrast typography and turquoise accents.

| Feature | Status |
| --- | --- |
| Native NRO and SDL2 rendering | Initial prototype tested on hardware |
| Performance theme and modern typography | Implemented; hardware validation pending |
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
| + | Exit |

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
- [ ] Isolate and test BLE discovery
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
