# Sensor 02 — SparkFun SEN-19096 (Bosch BME688)

**Status: BURN-IN REQUIRED BEFORE GAS TESTING — TPH testable immediately**
**MCU:** Teensy 4.1, Arduino IDE 2.x

> **This document supersedes an earlier draft that contained three errors:**
> wrong default I²C address (said 0x77, actually **0x76**), wrong library
> (said Bosch BME68x, SparkFun actually uses **SV-Zanshin's BME680 library**),
> and wrong burn-in time (said "several minutes", actually **48 hours**).

---

## 0. DO THIS FIRST — 48-hour burn-in

**At first use, the sensor requires a minimum 48 hours of powered burn-in.** At every subsequent use, 30 minutes of operation must pass before gas data is valid. (Bosch's own BME688 eval-board video says at least 24 h; SparkFun's guide says 48 h. Use 48 h.)

**Burn-in = simply leave it powered.** No special sketch required.

**Practical plan:** wire it up, load the example, leave it running, and test the soil moisture and TDS sensors meanwhile. Come back in two days for the gas validation.

**TPH (temperature / pressure / humidity) is valid immediately** — those channels need no burn-in. Test and sign those off today.

## 0b. DO NOT TOUCH THE METAL CAP

Touching the metallic casing contaminates the gas-scanning element. **SparkFun states there are currently no known decontamination instructions.** This is irreversible. Handle by PCB edges only.

---

## 1. The sensor

Bosch BME68x — four sensors in one 3 × 3 × 0.93 mm package: gas, pressure, temperature, humidity. The BME688 is a drop-in replacement for the BME680, adding gas-scanning (VSC/H₂S detection) and AI-algorithm support.

| Parameter | Value |
|---|---|
| Supply | 1.71–3.6 V (VDD), 3.3 V on Qwiic |
| Interface | I²C and SPI |
| **I²C address** | **0x76 default** (BME688). 0x77 by cutting and re-soldering the ADR jumper. *(BME680 is the opposite: 0x77 default.)* |
| I²C pull-ups | **2.2 kΩ on-board**, jumper closed by default. Can be cut. |
| Modes | Sleep (default), Forced (low power, single measurement), Parallel (heater runs alongside TPH) |
| Temperature | 0–65 °C, ±0.5–1.0 °C, 0.01 °C resolution |
| Humidity | 10–90 %RH, ±3 %RH (20–80 %RH), 0.008 %RH resolution |
| Pressure | 300–1100 hPa, ±0.6 hPa, 0.18 Pa resolution |
| Current | 0.9 mA LP mode; **3.9 mA standard gas scan mode** |
| Gas scan speed | 10.8 s / scan (standard) |

---

## 2. Wiring

| Signal | Board | Teensy 4.1 |
|---|---|---|
| SDA | SDA | **18** |
| SCL | SCL | **19** |
| VCC | 3V3 | **3.3V** |
| GND | GND | GND |

Shares the bus with the SCD41 — both may be connected at once (0x62 and 0x76).

**Bus benefit:** this board's 2.2 kΩ pull-ups will strengthen the bus, which currently relies on Teensy's internal pull-ups only.

**Placement:** keep physically distant from the MQ-4 / MQ-137 gas sensors. Their heaters will corrupt BME688 temperature and humidity readings.

**Solder jumpers on this board:** I²C pull-up (closed), Power LED (closed), ADR (sets 0x76/0x77), CSB (pulled up for I²C; must be cut along with ADR for SPI).

---

## 3. Software — SparkFun's own path

SparkFun's hookup guide uses the **BME680 Arduino Library by SV-Zanshin**, not Bosch's.

1. Library Manager → search **"BME680"** → install the one authored by **SV-Zanshin**
2. **File → Examples → BME680 → I2CDemo**
3. Select Teensy 4.1, upload, serial monitor at **115200**

Output: temperature, humidity, pressure, altitude and raw gas resistance every five seconds.

**Optional edit** — the library auto-scans both addresses, but to pin it explicitly:

```cpp
// change this:
while (!BME680.begin(I2C_STANDARD_MODE)) {
// to this:
while (!BME680.begin(I2C_STANDARD_MODE, 0x76)) {
```

### The other libraries, and when they matter

| Library | Use it for |
|---|---|
| **SV-Zanshin BME680** | Bring-up. TPH + raw gas resistance. **Start here.** |
| **Bosch-BME68x-Library** | Heater profiles, parallel mode, gas-scan control |
| **Bosch-BSEC2-Library** | IAQ index, bVOC/CO₂-equivalents, AI gas classification. **Note: BSEC2 is only compatible with some ESP32 microcontrollers — likely NOT usable on Teensy 4.1.** |

**Do not report raw gas resistance as "air quality".** It has no calibrated units.

---

## 4. Test procedure

### Phase A — TPH, today

| # | Step | Expected |
|---|---|---|
| 1 | I²C scan | `0x76` appears (plus `0x62` if SCD41 still connected) |
| 2 | Upload I2CDemo, open monitor at 115200 | Init message, then readings every 5 s |
| 3 | Temperature | Within 1–2 °C of room. Should read **lower** than the SCD41. |
| 4 | Humidity | Plausible; tracks inversely with T at constant absolute humidity |
| 5 | Pressure | ~1000–1015 hPa (Schmalkalden ≈ 300 m) |
| 6 | Cross-check T/RH against SCD41 | Both should agree on *direction* of change |
| 7 | Cold boot | Unplug USB, replug — must init and read unattended |

### Phase B — gas, after 48 h burn-in

| # | Step | Expected |
|---|---|---|
| 8 | 30 min warm-up from cold | Resistance drifts, then stabilises |
| 9 | Record stable baseline resistance | Note the value — it is your reference |
| 10 | VOC response: alcohol wipe or marker near sensor | **Resistance DROPS sharply** |
| 11 | Remove source | Resistance recovers toward baseline |
| 12 | 1 h stability | No dropouts |

---

## 5. What to expect / how to read it

| Quantity | Notes |
|---|---|
| Gas resistance | **Lower resistance = higher gas concentration.** Absolute ohms are meaningless — only *changes* matter. |
| Temperature | Reads slightly high. Residual heat from the gas hot plate skews readings *after* the heating phase. Measure the average deviation and subtract it. |
| Altitude | Derived from pressure using sea-level 1013.25 hPa. Weather changes it. Adjust the reference for real altitude accuracy. |

---

## 6. RESULTS — fill in

**Burn-in started (date/time):**
**Burn-in complete (+48 h):**
**I²C address found:**

### Phase A — TPH

| Test | Result | Notes |
|---|---|---|
| I²C scan | | |
| Init message | | |
| Temperature | | |
| Humidity | | |
| Pressure | | |
| T vs SCD41 delta | | |
| Cold boot | | |

### Phase B — gas (after burn-in)

| Test | Result | Notes |
|---|---|---|
| Stable baseline resistance | | |
| VOC response (drop) | | |
| Recovery | | |
| 1 h stability | | |

**What failed:**

**What looked like a failure but wasn't:**

**Verdict:** PASS / FAIL / RETEST

---

## 7. Known issues

| Issue | Confidence | Detail |
|---|---|---|
| 48 h burn-in mandatory | Certain | Gas data before this is invalid. 30 min warm-up on every subsequent use. |
| Metal cap contamination | Certain | Irreversible. No decontamination procedure exists. |
| Address confusion | Certain | BME688 = 0x76, BME680 = 0x77. Opposite defaults. Easy to get wrong from BME680 documentation. |
| Raw gas ≠ IAQ | Certain | Needs BSEC. Do not present resistance as air quality. |
| BSEC2 platform support | Likely | Only compatible with some ESP32 boards. Probably unusable on Teensy 4.1 — verify against Bosch's tested-boards list before planning around it. |
| Temperature skew | Certain | Gas hot plate residual heat. Characterise the offset and subtract. |
| MQ heater interference | Certain | Physical separation required in final layout. |
