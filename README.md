# 🚗 Smart Car Automation using ESP32 & Blynk IoT

[![Platform](https://img.shields.io/badge/Platform-ESP32-blue)](#)
[![Language](https://img.shields.io/badge/Language-Embedded%20C%2B%2B-orange)](#)
[![IoT](https://img.shields.io/badge/IoT-Blynk-green)](#)
[![IDE](https://img.shields.io/badge/IDE-Arduino%20IDE-informational)](#)
[![Project](https://img.shields.io/badge/Project-Automotive%20BCM-red)](#)

## Overview

This project is an IoT-based **Smart Car Body Control Module (BCM) prototype**
developed using an **ESP32** and **Blynk IoT**.

The prototype demonstrates how multiple vehicle body-control functions can be
implemented using Embedded C++ and an IoT dashboard.

### Project Focus

- Power Window Control
- Child Lock
- Engine Start / Stop
- Automatic Door Lock / Unlock
- Cabin Light
- Welcome Light
- Battery Monitoring
- Temperature Monitoring
- Rain Detection Framework
- Wi-Fi Auto Recovery
- Wi-Fi Signal Strength Monitoring
- Emergency Stop

> **Important:** This is an educational prototype. It is not intended to be
> connected directly to a road-going vehicle without proper automotive-grade
> isolation, protection, interlocks, and validation.

---

## 🎯 Objectives

1. Develop an ESP32-based automotive body-control prototype.
2. Demonstrate remote control through Blynk IoT.
3. Implement timed relay control for power-window operation.
4. Implement safety-oriented logic such as Child Lock and Emergency Stop.
5. Monitor battery voltage and system status.
6. Demonstrate Wi-Fi and Blynk reconnection handling.
7. Build a modular codebase suitable for learning, demonstration, and interview discussion.

---

## ✨ Features

### Vehicle Control
- Individual control of four power windows
- Group Window UP
- Group Window DOWN
- Child Lock for rear windows
- Engine Start / Stop
- Automatic central locking after engine start
- Automatic unlocking when engine stops
- Central Lock / Unlock
- Cabin Light
- Welcome Light after unlock
- Horn control
- Hazard control
- Emergency Stop

### Monitoring
- Battery voltage
- Battery health status
- Low-battery warning
- Cabin temperature framework
- Engine temperature framework
- Engine-overheat warning
- Rain detection framework
- Door-status framework
- Headlight status
- Parking-light status
- Wi-Fi connection status
- Wi-Fi RSSI / signal quality

### IoT / Reliability
- Blynk dashboard
- Dashboard state synchronization
- Wi-Fi reconnection
- Blynk reconnection
- Timed non-blocking actions using `BlynkTimer`

---

## 🧰 Hardware

The prototype is designed around:

- ESP32 development board
- 16-channel active-LOW relay module
- LED indicators for prototype status indication
- Battery voltage divider
- Prototype loads / indicators
- 5 V relay supply
- Jumper wires / breadboard or prototype wiring

### Planned / Future Sensor Integration

- DS18B20 or another suitable temperature sensor
- Rain sensor
- Door switches
- Automotive-grade input protection and isolation

---

## 💻 Software

- Arduino IDE
- Embedded C++
- Blynk IoT
- ESP32 Wi-Fi library
- GitHub

---

## 🏗️ System Architecture

```text
+-----------------------+
|   Blynk Mobile App    |
+-----------+-----------+
            |
            | Internet / Wi-Fi
            v
+-----------------------+
|      Blynk Cloud      |
+-----------+-----------+
            |
            v
+-----------------------+
|        ESP32          |
|                       |
|  Control Logic        |
|  State Management     |
|  Timers               |
|  Monitoring           |
|  Wi-Fi Recovery       |
+-----------+-----------+
            |
            v
+-----------------------+
|   16-Channel Relay    |
|       Module          |
+-----------+-----------+
            |
            v
+--------------------------------+
| Windows | Engine | Lock | AC   |
| Light   | Horn   | Hazard | etc|
+--------------------------------+
```

---

## 🔌 Relay Mapping

| Relay Index | Function |
|---:|---|
| 0 | Front Left Window UP |
| 1 | Front Left Window DOWN |
| 2 | Front Right Window UP |
| 3 | Front Right Window DOWN |
| 4 | Rear Left Window UP |
| 5 | Rear Left Window DOWN |
| 6 | Rear Right Window UP |
| 7 | Rear Right Window DOWN |
| 8 | Engine START |
| 9 | Engine STOP |
| 10 | AC |
| 11 | Cabin Light |
| 12 | Central Lock |
| 13 | Central Unlock |
| 14 | Horn |
| 15 | Hazard |

> The relay module used in the prototype is treated as **active LOW**:
> `LOW = ON`, `HIGH = OFF`.

---

## 📱 Blynk Virtual Pin Map

| Virtual Pin | Function |
|---|---|
| V0 | FL Window UP |
| V1 | FL Window DOWN |
| V2 | FR Window UP |
| V3 | FR Window DOWN |
| V4 | RL Window UP |
| V5 | RL Window DOWN |
| V6 | RR Window UP |
| V7 | RR Window DOWN |
| V8 | Engine START |
| V9 | Engine STOP |
| V10 | AC |
| V11 | Cabin Light |
| V12 | Central Lock |
| V13 | Central Unlock |
| V14 | Horn |
| V15 | Hazard |
| V16 | Emergency Stop |
| V17 | All Windows UP |
| V18 | All Windows DOWN |
| V19 | Child Lock |
| V20 | Engine Running |
| V21 | Car Locked |
| V22 | Child Lock Status |
| V23 | AC Status |
| V24 | Cabin Light Status |
| V26 | Wi-Fi / Blynk Connected |
| V27 | Battery Voltage |
| V28 | Low Battery Warning |
| V29 | Battery Health |
| V30 | Cabin Temperature |
| V31 | High Cabin Temperature |
| V32 | Engine Temperature |
| V33 | Engine Overheat |
| V34 | Rain Detected |
| V35 | Driver Door |
| V36 | Front Passenger Door |
| V37 | Rear Left Door |
| V38 | Rear Right Door |
| V39 | Headlights |
| V40 | Parking Lights |
| V41 | Wi-Fi RSSI |
| V42 | Wi-Fi Signal Quality |

---

## ⏱️ Timed Control

The prototype uses `BlynkTimer` for timed actions.

Example:

```cpp
timer.setTimeout(3000, stopFLUp);
```

The three-second window operation is a **prototype timing value** and can be
calibrated according to the motor, mechanism, and application.

Sequential group-window operation is used instead of starting all four motors
at exactly the same time.

---

## 🔋 Battery Monitoring

The battery input uses an ADC voltage-divider arrangement.

The prototype software:

- Reads the ESP32 ADC
- Converts ADC counts to ADC voltage
- Applies the divider ratio
- Displays battery voltage on Blynk
- Provides battery-health text
- Generates a low-battery warning

The threshold values in the prototype are software demonstration values and
should be recalibrated for the actual battery, divider tolerance, ADC reference,
and operating conditions.

---

## 🌡️ Temperature Monitoring

The current software contains a **simulation framework** for cabin and engine
temperature.

This allows the dashboard and warning logic to be tested before the physical
temperature sensors are integrated.

The code can later be connected to real sensor inputs.

---

## 🌧️ Rain Detection

The prototype includes a rain-detection framework.

When rain is detected, the demonstration logic:

1. Indicates rain on the dashboard.
2. Turns on the headlight status indication.
3. Commands the windows to close sequentially.

A real vehicle implementation would require appropriate sensor conditioning,
motor protection, obstruction detection, and automotive safety validation.

---

## 📶 Wi-Fi Reliability

The project includes:

- Wi-Fi connection monitoring
- Automatic Wi-Fi reconnection
- Blynk reconnection
- Wi-Fi RSSI monitoring
- Signal-quality indication
- Dashboard connection status

This is important because an IoT control system should not depend on a single
successful connection at startup.

---

## 🛡️ Safety / Prototype Considerations

This project is a **low-voltage educational prototype**.

For a real automotive implementation, additional engineering would be required,
including:

- Automotive-rated controllers
- CAN / LIN communication
- Fusing and power protection
- Reverse-polarity protection
- Transient / load-dump protection
- Galvanic isolation where appropriate
- Watchdog and fail-safe design
- Motor current sensing
- Window anti-pinch protection
- Hardware interlocks
- Secure authentication
- Functional safety analysis
- EMC/EMI validation
- Automotive environmental testing

---

## 📁 Repository Structure

```text
Smart-Car-Automation-ESP32/
│
├── README.md
├── LICENSE
├── .gitignore
│
├── Code/
│   └── Smart_Car_Automation.ino
│
├── Circuit/
│   └── WIRING_NOTES.md
│
├── Images/
│   └── README.md
│
├── Screenshots/
│   └── README.md
│
├── Documents/
│   ├── PROJECT_DOCUMENTATION.md
│   └── INTERVIEW_GUIDE.md
│
└── Videos/
    └── DEMO_VIDEO.md
```

---

## 🎥 Demonstration

A demonstration video should show:

1. ESP32 and relay hardware
2. Blynk dashboard
3. Individual window operation
4. Group window operation
5. Child Lock
6. Engine Start / Stop
7. Automatic Lock / Unlock
8. Cabin Light / Welcome Light
9. Battery monitoring
10. Temperature monitoring
11. Rain-detection demonstration
12. Wi-Fi reconnection / signal strength
13. Emergency Stop

See `Videos/DEMO_VIDEO.md` for the recommended recording format.

---

## 🚀 Future Scope

- Real automotive temperature sensors
- Real rain sensor integration
- Door switch inputs
- CAN / LIN communication
- OBD-II diagnostics
- GPS tracking
- GSM / cellular alerts
- OTA firmware updates
- Secure mobile authentication
- Current sensing for window motors
- Anti-pinch window protection
- Voice control
- Vehicle diagnostics
- Integration with an automotive-grade BCM

---

## 🎓 Concepts Demonstrated

- Embedded C++
- ESP32 GPIO
- Relay control
- Active-LOW logic
- State variables and flags
- Timers
- Event-driven programming
- IoT communication
- Blynk virtual pins
- Wi-Fi communication
- Automatic reconnection
- ADC voltage measurement
- Voltage-divider calculation
- Safety-oriented control logic
- Modular embedded software design

---

## 👩‍💻 Author

**Narala Heshma Sree**  
B.Tech – Electrical and Electronics Engineering  
SRM Institute of Science and Technology

---

## 📄 License

This project is released under the MIT License for educational and portfolio
purposes. See `LICENSE` for details.
