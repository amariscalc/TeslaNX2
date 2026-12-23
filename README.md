# TeslaNX2

Native experimental Tesla digital instrument panel for Nintendo Switch 2.

## Status — 0.0.2-alpha

Performance-themed graphics-only prototype using SDL2 and libounce. All displayed values are simulated. No vehicle connection or Bluetooth initialization is implemented yet. Do not use this prototype while driving.

## Build

Requires Docker and the ounce-devkit image with SDL2 installed.

```sh
bash switch2.sh
```

Output: `dist/switch/TeslaNX2/TeslaNX2.nro`.

## Controls

- D-pad up/down: adjust simulated speed.
- Plus: exit.

## Roadmap

- Native rendering and stable exit.
- Isolated BLE discovery and authorized read-only vehicle pairing.
- Validate supported telemetry fields, update frequency and latency.
- Explicit stale-data and disconnected states.
- Configurable dashboard themes.

References: [Tesla Vehicle Command SDK](https://github.com/teslamotors/vehicle-command), [Fleet Telemetry](https://github.com/teslamotors/fleet-telemetry).

TeslaNX2 is an independent project, not affiliated with Tesla or Nintendo. Never substitute it for the official vehicle instrumentation.
