# LEAP-ONE Science Payload — Sensor Bring-Up

Sensor characterisation and firmware for the ERC science payload. **Teensy 4.1**, Arduino IDE 2.x.

Each sensor has its own folder containing a field-reference README, its sketch, its full test report, and its raw data. Sensors are brought up **one at a time** — nothing gets added until the previous one passes.

> Standalone bring-up repo, intended to be merged into the main payload structure.
> **Fork or add as a remote — don't copy-paste**, or the commit history is lost.

---

## Sensors

| # | Sensor | Measures | Status |
|---|---|---|---|
| [00](sensors/00_i2c_scan/) | I²C scanner | *tool* | — |
| [01](sensors/01_scd41/) | Sensirion SEK-SCD41 | CO₂, T, RH | ✅ **PASS** |
| [02](sensors/02_bme688/) | SparkFun BME688 | T, P, RH, gas | ⏳ 48 h burn-in required |
| [03](sensors/03_sen0193_soil/) | DFRobot SEN0193 | soil moisture | ✅ **PASS** |
| [04](sensors/04_sen0244_tds/) | DFRobot SEN0244 | TDS / EC | 🔶 salt test pending |
| [05](sensors/05_ds18b20/) | DFRobot SEN0511 | soil temperature | ⛔ needs 4.7 kΩ |
| [06](sensors/06_sen0165_orp/) | DFRobot SEN0165 | ORP | ⛔ divider + 5 V |
| [07](sensors/07_sen0189_turbidity/) | DFRobot SEN0189 | turbidity | ⛔ divider + 5 V |
| [08](sensors/08_mq4/) | DFRobot SEN0129 | CH₄ | ⛔ divider + 5 V + burn-in |
| [09](sensors/09_mq137/) | Soldered 333113 | NH₃ | 🔴 **datasheet missing — do not wire** |
| [10](sensors/10_ph/) | DFRobot pH | pH | 🔴 **SKU unknown — do not wire** |

---

## 🔴 Platform rules — read before touching hardware

| # | Rule |
|---|---|
| **P1** | **A4/A5 ARE pins 18/19** — the I²C pins. With `Wire` in use they're unavailable as analog inputs. Use A0–A3 (14–17) and A6–A9 (20–23). |
| **P2** | Teensy 4.1 analog inputs are **NOT 5 V tolerant.** 3.3 V absolute max, no protection diodes. Every 5 V analog signal needs a divider. |
| **P3** | **A level shifter cannot be used on analog signals.** BSS138/TXS0108 parts are digital logic translators. There is no job for one in this project. |
| **P4** | I²C works on **Teensy internal pull-ups only** at 100 kHz on short wiring. Verified: 188 samples, 0 failures. |
| **P5** | The 10 kΩ resistors on the parts list are for **dividers only**. The only pull-up needed is 4.7 kΩ for the DS18B20. |
| **P6** | USB **cannot** power the full rig. The 5 V group draws ~355 mA before the Teensy's own ~100 mA. External 5 V ≥2 A required. |
| **P7** | **Run the I²C scanner before assuming any address.** Two parts here deviate from their own documentation. |

---

## Folder layout

```
sensors/NN_name/
  README.md      <- field reference: wiring, calibration, expected values,
                    troubleshooting. Read this at the bench.
  REPORT.md      <- full test report: what was done, what failed, raw results
  firmware/      <- the sketch
  data/          <- raw CSV logs
```

**README = what you need in 30 seconds. REPORT = the evidence behind it.**

---

## Toolchain

1. Arduino IDE **2.0.4+**
2. Preferences → Additional boards manager URLs:
   `https://www.pjrc.com/teensy/package_teensy_index.json`
3. Restart IDE → Board Manager → **Teensy (for Arduino IDE 2.0.4 or later)**
4. Tools → Board → Teensy → **Teensy 4.1**

Linux: also needs PJRC's `00-teensy.rules` in `/etc/udev/rules.d/`.

### Libraries
| Sensor | Library |
|---|---|
| SCD41 | `Sensirion I2C SCD4x` + `Sensirion Core` (install both) |
| BME688 | `BME680` by SV-Zanshin |
| DS18B20 | `OneWire` + `DallasTemperature` |
| All analog sensors | *none* — plain `analogRead()` |

---

## Things that have already cost us time

**SCD41 cable colours contradict its own datasheet.** Sensirion's PDF says yellow=SCL, green=SDA. Our unit is the opposite. Wiring per the PDF gives "0 devices found". Cable is now physically labelled.

**BME688 needs 48 h burn-in** before gas data is valid, 30 min on every subsequent power-up. **Never touch the metal cap** — contamination is irreversible.

**SEN0193 insertion depth matters more than moisture does.** Half-inserted reads roughly the midpoint between air and soil regardless of actual water content. A fixed-depth mount is required before any comparative measurement.

**SEN0244 cannot go into soil.** Two-electrode conductivity in soil measures contact resistance, not salinity. Soil salinity requires a 1:5 extract (20 g soil : 100 mL distilled water).

**Sensor libraries get renamed.** The SCD4x library renamed its class in v2.0 — every pre-2025 tutorial fails to compile. Check the bundled examples, not blog posts.

---

## Blocked on parts (~€50)

| Item | Qty | Unblocks |
|---|---|---|
| 10 kΩ 1 % | 8 | dividers — sensors 06, 07, 08, 09 |
| 4.7 kΩ | 2 | DS18B20 (05) |
| 100 nF | 10 | ADC filtering after dividers |
| 5 V regulated ≥2 A | 1 | the whole 5 V group |
| ORP standard (Zobell) | 1 | ORP calibration — **pH buffer will not work** |
| Conductivity standard 1413 µS/cm | 1 | absolute TDS accuracy |

## Open questions

1. **MQ-137 datasheet** — Soldered 333113 pinout unverified
2. **pH probe SKU** — DFRobot has 6+ variants at different voltages
3. **Soil EC method** — 1:5 manual extract vs RS485 in-situ probe
4. **SEN0193 fixed-depth mount** — needed before comparative measurements

---

## Conventions

- All sketches print **CSV with a header line** — paste straight into a sheet
- Long runs print `# good/fail/zero` every 5 min. **`fail 0` is the pass criterion.**
- **Discard the first `analogRead()` after reset** — the first conversion reads high
- Calibration constants sit at the top of each sketch, marked per-unit. **Recalibrate per unit.**
