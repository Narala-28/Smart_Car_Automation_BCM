# Wiring Notes

## Prototype Architecture

ESP32 GPIO outputs -> 16-channel active-LOW relay module -> prototype loads/LED indicators.

## Relay Outputs

| ESP32 GPIO | Relay Index | Function |
|---:|---:|---|
| 23 | 0 | FL Window UP |
| 22 | 1 | FL Window DOWN |
| 21 | 2 | FR Window UP |
| 19 | 3 | FR Window DOWN |
| 18 | 4 | RL Window UP |
| 5 | 5 | RL Window DOWN |
| 17 | 6 | RR Window UP |
| 16 | 7 | RR Window DOWN |
| 4 | 8 | Engine START |
| 32 | 9 | Engine STOP |
| 14 | 10 | AC |
| 15 | 11 | Cabin Light |
| 25 | 12 | Central Lock |
| 26 | 13 | Central Unlock |
| 27 | 14 | Horn |
| 33 | 15 | Hazard |

## Battery ADC

The prototype uses GPIO34 as the battery-voltage ADC input through a resistor
divider. The exact divider values and calibration must match the physical
hardware used.

## Important Safety Note

Do not connect this prototype directly to a vehicle's production wiring.
Automotive loads can generate high transient voltages and high currents.
Use suitable fusing, isolation, protection, and automotive-rated interfaces
before any real-vehicle integration.
