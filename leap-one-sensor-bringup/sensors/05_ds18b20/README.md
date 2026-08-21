# 05 — DS18B20 (Soil Temperature)

**DFRobot SEN0511** · 1-Wire · 3.3 V · ⛔ **BLOCKED — needs 4.7 kΩ resistor**

---

## Wire it

| Signal | Teensy 4.1 |
|---|---|
| DATA | pin 2 |
| VDD | 3.3V |
| GND | GND |

**Plus a 4.7 kΩ pull-up from DATA to 3.3V.** This is mandatory for 1-Wire.

### Workaround without the resistor
```cpp
pinMode(2, INPUT_PULLUP);   // BEFORE oneWire.begin()
```
Teensy's internal pull-up (~22 kΩ) is weak for 1-Wire but often works on a short single-device bus. **If you get `-127.00`, the pull-up is too weak** — that's the resistor, not a dead sensor.

> **Use normal power, NOT parasite power.** Parasite mode causes most flaky-reading reports.

## Run it

**Libraries:** `OneWire` + `DallasTemperature` (community standard, not DFRobot's)

## Calibration

None. Factory calibrated, ±0.5 °C. Configurable 9–12 bit resolution.

## Expected

Room temperature ±0.5 °C.

## ⚠️ Failure codes — memorise these

| Reading | Meaning |
|---|---|
| **`-127.00`** | **No device found.** Wiring or pull-up too weak. |
| **`85.00`** | **Conversion never completed.** This is the chip's power-on default value, NOT a real temperature. Timing or power issue. |

## Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| `-127.00` | No device / weak pull-up | Fit the 4.7 kΩ |
| `85.00` | Conversion didn't finish | Check power; increase conversion delay |
| Device count 1 but temps wildly wrong | **Counterfeit chip** | Widespread problem. Also suspect if resolution settings don't stick. |
| Flaky readings | Parasite power | Connect VDD properly |

## Why this matters beyond soil temp

**The TDS sensor needs this.** Conductivity changes ~2 %/°C and SEN0244 has no temperature sensor — it currently hardcodes 25 °C. Wiring this into the TDS calculation is a blocked TODO.

## Check on arrival

Confirm a 4.7 kΩ resistor is actually in the box. Some DFRobot DS18B20 variants include it, some don't.
