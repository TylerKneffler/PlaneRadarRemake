# Radar Flight Path Simulator

A radar simulation system written in C that processes flight path data from JSON files and simulates aircraft movement over time with velocity changes.

## Features

- **JSON Flight Data Parser**: Custom lightweight JSON parser for flight path data
- **Real-time Simulation**: Simulates aircraft positions based on velocity changes over time
- **Multiple Aircraft Support**: Track multiple aircraft simultaneously
- **Configurable Time Steps**: Adjust simulation granularity
- **Velocity Changes**: Support for dynamic velocity changes at specified times

## Project Structure

```
PlaneRadarRemake/
├── main.c                  - Main program entry point
├── json_parser.h           - JSON parser header
├── json_parser.c           - JSON parser implementation
├── radar_simulation.h      - Simulation engine header
├── radar_simulation.c      - Simulation engine implementation
├── flight_data.json        - Example flight data
├── Makefile               - Build configuration
└── README.md              - This file
```

## Building

### Prerequisites

For GUI mode, you need SDL2 and SDL2_ttf:

**Windows (using vcpkg):**
```bash
# Install vcpkg if not installed
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg integrate install

# Install SDL2 libraries
vcpkg install sdl2:x64-windows sdl2-ttf:x64-windows
```

Or run the provided script:
```bash
install_sdl.bat
```

### Windows Build (with SDL2 GUI)
```bash
clang -o radar_sim.exe main.c json_parser.c radar_simulation.c radar_display.c radar_display_sdl.c -IC:\vcpkg\installed\x64-windows\include -LC:\vcpkg\installed\x64-windows\lib -lSDL2 -lSDL2_ttf
```

### Windows Build (Console Only)
```bash
clang -o radar_sim.exe main.c json_parser.c radar_simulation.c radar_display.c
```

### Linux/Mac
```bash
make
```

## Usage

Run with default settings:
```bash
./radar_sim
```

Specify custom JSON file:
```bash
./radar_sim my_flight_data.json
```

Specify custom parameters (file, time_step, max_time):
```bash
./radar_sim flight_data.json 0.5 60.0
```

## JSON Format

The flight data JSON file should have the following structure:

```json
{
  "flights": [
    {
      "callsign": "A123",
      "start_x": -5000,
      "start_y": -3000,
      "velocity_changes": [
        {
          "time": 0.0,
          "vx": 150,
          "vy": 120
        },
        {
          "time": 15.0,
          "vx": 180,
          "vy": 100
        }
      ]
    }
  ]
}
```

### Fields:
- **callsign**: Aircraft identifier (string, max 15 chars)
- **start_x**: Initial X position in meters (double)
- **start_y**: Initial Y position in meters (double)
- **velocity_changes**: Array of velocity changes over time
  - **time**: Time in seconds when velocity changes (double)
  - **vx**: X-component of velocity in m/s (double)
  - **vy**: Y-component of velocity in m/s (double)

## Example Output

```
╔════════════════════════════════════════════════════════════════════╗
║              RADAR FLIGHT PATH SIMULATOR v1.0                      ║
╚════════════════════════════════════════════════════════════════════╝

Loading flight data from: flight_data.json

Flight Data Summary:
Total flights: 3

Flight 1: A123
  Start position: (-5000.00, -3000.00)
  Velocity changes: 3
    Time 0.0s: velocity (150.00, 120.00) m/s
    Time 15.0s: velocity (180.00, 100.00) m/s
    Time 30.0s: velocity (160.00, 80.00) m/s

=== Time: 0.00 seconds ===
Callsign         X (m)        Y (m)     Vx (m/s)     Vy (m/s)      Speed
------------------------------------------------------------------------
A123         -5000.00     -3000.00       150.00       120.00     192.09
B456         -8000.00      2000.00       200.00       -50.00     206.16
C789          3000.00      4000.00      -100.00      -180.00     205.91
```

## Technical Details

- **Language**: C (C11 standard)
- **Dependencies**: Standard C library, math library (-lm)
- **Coordinate System**: 2D Cartesian (meters)
- **Velocity Units**: meters per second (m/s)
- **Time Units**: seconds

## License

This is a demonstration project for radar simulation purposes.
