# SmartFeed

SmartFeed is an embedded IoT project designed to automate dry food
dispensing for pets using an ESP32-S3 microcontroller, a stepper-driven
dispensing mechanism, and weight-based portion verification.

The project was inspired by the need to maintain a consistent feeding
schedule for my cat while attending university.

## Features

### Implemented
- Serial command processing
- Finite-state machine for feeding operations
- RGB LED status indicators
- Input normalization and validation
- Invalid state transition handling
- Simulated dispensing and fault recovery

### Planned
- Stepper motor control
- Load-cell calibration and weight measurement
- Automated portion verification
- Mechanical jam detection and recovery
- Configurable feeding schedules
- Offline operation
- Wi-Fi-enabled web dashboard
- Feeding history and analytics

## Technology Stack

- C++
- Arduino Framework
- ESP32-S3
- Git and GitHub

## Hardware Components

| Component | Purpose |
|-----------|---------|
| ESP32-S3 N8R8 | Main microcontroller |
| NEMA 17 Stepper Motor | Dispensing wheel rotation |
| DRV8825 | Stepper motor driver |
| HX711 | Load-cell signal amplification |
| 5kg Load Cell | Food weight measurement |
| 12V 3A Power Supply | Main power source |
| 5V Buck Converter | Microcontroller power regulation |

## System Architecture

The firmware uses a finite-state machine to manage feeding
operations and prevent invalid state transitions.

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> DISPENSING : FEED
    IDLE --> VERIFYING : VERIFY
    DISPENSING --> VERIFYING : VERIFY
    VERIFYING --> VERIFYING : VERIFY
    VERIFYING --> IDLE : SUCCESS
    DISPENSING --> ERROR : JAM
    VERIFYING --> ERROR : JAM
    ERROR --> IDLE : RESET
    DISPENSING --> IDLE : RESET
    VERIFYING --> IDLE : RESET
    IDLE --> IDLE : RESET
```

## State Indicators

| State | LED Color | Description |
|-------|-----------|-------------|
| IDLE | Green | Awaiting commands |
| DISPENSING | Yellow | Simulated food dispensing |
| VERIFYING | Blue | Simulated portion verification |
| ERROR | Red | Simulated dispensing failure |

## Supported Commands

| Command | Function |
|---------|----------|
| FEED | Initiate a simulated feeding cycle |
| VERIFY | Enter verification state |
| SUCCESS | Confirm simulated delivery |
| JAM | Simulate a dispensing failure |
| RESET | Return to idle state |
| STATUS | Display the current system state |

## Getting Started

1. Install Arduino IDE.
2. Install the ESP32 board package by Espressif Systems.
3. Open `firmware/SmartFeed/SmartFeed.ino`.
4. Select ESP32S3 Dev Module.
5. Enable USB CDC On Boot.
6. Configure 8MB flash and OPI PSRAM.
7. Upload the firmware.
8. Open the Serial Monitor at 115200 baud with newline enabled.

## Development Roadmap

- [x] Microcontroller configuration
- [x] Serial communication
- [x] RGB hardware abstraction
- [x] Command processing
- [x] State transition validation
- [ ] Non-blocking feeding simulation
- [ ] Weight sensor integration
- [ ] Motor control
- [ ] Mechanical assembly
- [ ] Automated scheduling
- [ ] Web dashboard
- [ ] Reliability testing

## Project Status

Currently in the firmware prototyping phase. Feeding operations
and mechanical failures are simulated through serial commands.
Physical food dispensing has not yet been implemented.