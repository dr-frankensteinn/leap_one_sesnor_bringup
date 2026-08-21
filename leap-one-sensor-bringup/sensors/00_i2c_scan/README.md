# 00 — I²C Scanner

**Tool, not a sensor.** Run this first whenever adding an I²C device.

## Why

**Do not assume an address from a datasheet.** Two parts in this project deviate from their documentation. Scanning takes 5 seconds and saves an hour.

## Known addresses

| Address | Device |
|---|---|
| `0x62` | SCD41 |
| `0x76` | BME688 (default) |
| `0x77` | BME688 alt (ADR jumper cut) / BME680 default |

## Run

```
firmware/00_i2c_scan/00_i2c_scan.ino
```
Serial @ 115200.

## If nothing is found

1. **SDA/SCL swapped** — SDA=18, SCL=19. This has already caught us once (SCD41 cable colours are inverted vs its datasheet).
2. **Measure power at the sensor end**, not at the Teensy. JST connectors seat badly.
3. **Try `Wire.setClock(50000)`** — weak pull-ups need slower edges.

## Pull-ups

Verified working with **Teensy 4.1 internal pull-ups only**, 100 kHz, short breadboard wire — 188 samples, 0 failures on the SCD41. No external I²C resistors fitted or needed.
