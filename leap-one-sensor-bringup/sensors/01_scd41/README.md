# 01 — SCD41 (CO₂ / Temp / Humidity)

**Sensirion SEK-SCD41** · I²C `0x62` · 3.3 V · ✅ **PASS**

---

## Wire it

| Cable | Signal | Teensy 4.1 |
|---|---|---|
| **GREEN** | SCL | 19 |
| **YELLOW** | SDA | 18 |
| RED | VDD | **3.3V** |
| BLACK | GND | GND |

> ⚠️ **THE DATASHEET IS WRONG.** Sensirion's PDF says yellow=SCL, green=SDA. **Our cable is the opposite.** Cable is physically labelled — trust the label, not the PDF.

> ⚠️ **3.3V only.** At 5 V the I²C lines idle at 5 V and kill the Teensy.

No external pull-ups needed. Teensy's internal ones work fine.

## Run it

**Library:** `Sensirion I2C SCD4x` + `Sensirion Core` (install both separately)

```
firmware/01_scd41/01_scd41.ino
```

Serial monitor @ **115200**. Output is CSV: `time_s,co2,temp,rh`

> ⚠️ **v2.0 renamed everything.** Class is `SensirionI2cScd4x` — lowercase `c`. Any tutorial from before 2025 will NOT compile.

---

## Calibration

**None needed. Do not recalibrate.** Factory calibration is good.

Our unit reads correct ambient (~412 ppm) out of the box, well inside spec of ±(40 ppm + 5% of reading).

### If someone insists on recalibrating (FRC)

Only do this if readings are clearly wrong — off by >100 ppm from a known reference.

```cpp
sensor.stopPeriodicMeasurement();
delay(500);
uint16_t correction = 0;
sensor.performForcedRecalibration(430, correction);  // 430 ppm = real 2026 outdoor
sensor.startPeriodicMeasurement();
```

**Prerequisites — skipping these makes it WORSE than not calibrating:**
1. Sensor must run in periodic measurement for **≥3 minutes in stable outdoor air** first
2. Must be genuinely fresh air — not your breath, not indoors near a window
3. Wait **≥5 days after unboxing** — shipping temporarily degrades accuracy
4. Target is **430 ppm**, not 400. Real outdoor CO₂ in 2026 is ~430.
5. Returns `0xFFFF` if it failed

---

## Expected readings

| Condition | CO₂ |
|---|---|
| Outdoor / window open | 410–430 ppm |
| Closed room, one person | 600–1200 ppm |
| Breathe on it | 800–2000+ ppm |

**Temperature reads 1–3 °C HIGH** — self-heating. Normal. Subtract it.

---

## Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| Scan finds nothing | SDA/SCL swapped | Swap them. Datasheet colours are wrong. |
| CO₂ stuck at 0 | Reading before first measurement | Wait 5 s. Sensor returns 0 for invalid samples. |
| Reads correct then dies | Rejected config command | Must `stopPeriodicMeasurement()` before any config change |
| Serial read fails on cold boot | Not enough power-up delay | Needs ~1 s. The `while(!Serial)` line provides this — if removed for headless, add `delay(1000)` |
| Intermittent CRC failures | Marginal bus | Drop to `Wire.setClock(50000)` |
| **Slow to recover after spike** | **NOT A FAULT** | Datasheet response time is **τ63 = 60 s**. ~90 s recovery is correct. |
| Baseline seems low | Warm-up settling | Runs low for the first ~30–50 min, then converges. Leave it. |

---

## Measured (2026-08-10)

Serial: `0xEF3EDD073BFE`

| | |
|---|---|
| Stability | **188 samples, 0 fail, 0 zero** |
| Settled baseline | 408–426 ppm |
| Breath test | 429 → 944 ppm, recovered |
| Cold boot | PASS (USB unplug/replug) |
| Sample rate | 5 s (fixed by periodic mode) |

Full details: [`REPORT.md`](REPORT.md)

---

## Don't

- Remove the white membrane on the sensor cap
- Power from 5 V
- Trust the datasheet's cable colours
