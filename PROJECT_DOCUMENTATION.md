# Project Documentation

## Project Title
Smart Car Automation using ESP32 & Blynk IoT

## Project Type
IoT-based Automotive Body Control Module prototype.

## Main Controller
ESP32 development board.

## Communication
Wi-Fi + Blynk IoT.

## Control Method
Blynk virtual-pin events are handled by `BLYNK_WRITE()` callbacks.
Timed operations use `BlynkTimer`.

## Main Demonstration Features

- Four power windows
- Child Lock
- Engine Start / Stop
- Automatic Lock / Unlock
- Cabin / Welcome Light
- AC
- Horn
- Hazard
- Emergency Stop
- Battery Monitoring
- Temperature Monitoring framework
- Rain Detection framework
- Door Status framework
- Headlight / Parking Light status
- Wi-Fi recovery
- Wi-Fi signal monitoring

## Important Design Decisions

### Active-LOW Relay
The prototype relay module is treated as active LOW:
LOW activates a relay and HIGH deactivates it.

### Window Timing
A three-second timeout is used as a prototype value. It can be calibrated
according to the actual motor and mechanism.

### Child Lock
Rear window commands are blocked when the child-lock flag is enabled.

### Automatic Lock / Unlock
The prototype automatically locks after engine start and unlocks when the
engine is stopped, matching the intended demonstration behavior.

### Network Recovery
Wi-Fi status and Blynk connectivity are checked independently so the system
can recover from communication interruptions.

## Prototype Limitations

Several sensor inputs are currently represented by simulation functions.
The project documentation intentionally identifies those functions as
simulation/framework code rather than claiming that the physical sensors are
already integrated.

## Real-World Upgrade Path

A production-grade automotive system would require automotive-grade
electronics, CAN/LIN communication, power protection, diagnostics, watchdogs,
security, EMC/EMI testing, anti-pinch protection, and functional-safety
engineering.
