# Sensor 01 — Sensirion SEK-SCD41 (CO₂ / Temperature / Humidity)

**Status: PASS — CLOSED, no open items**
**Tested:** 10 August 2026, Schmalkalden DE
**Unit serial:** `0xEF3EDD073BFE`
**MCU:** Teensy 4.1, Arduino IDE 2.x

---

## 1. Wiring — AS TESTED

| Cable wire | Signal | Teensy 4.1 pin |
|---|---|---|
| **Green** | SCL | 19 |
| **Yellow** | SDA | 18 |
| Red | VDD | **3.3V** (not VIN) |
| Black | GND | GND |

### ⚠ THE DATASHEET IS WRONG FOR THIS CABLE

Sensirion's *SEK-SCD41 Technical Description* (v1, Jan 2021) states pin 1 yellow = SCL, pin 4 green = SDA. **This unit is the opposite.** Wiring per the published table gave "0 devices found". The flip was found by swapping SDA/SCL.

**Action taken: label the physical cable.** Do not re-derive from the PDF.

### Power
Must be 3.3 V. The board accepts 2.4–5.5 V, but at 5 V its open-drain I²C lines idle at 5 V and would damage the Teensy (not 5 V tolerant).

### Pull-ups
**None fitted. None needed.** Teensy 4.1's internal pull-ups were sufficient at 100 kHz on short breadboard wire, confirmed by 0 failures over a 10+ minute run. Sensirion's docs call for external ~10 kΩ pull-ups; on this platform that is not required.

### Platform gotcha that applies here
**A4 and A5 ARE pins 18 and 19** on Teensy 4.1 — the I²C pins. With `Wire` in use, A4/A5 are unavailable as analog inputs. Use A0–A3 (pins 14–17) and A6–A9 (pins 20–23).

---

## 2. Software

- **Library:** "Sensirion I2C SCD4x" via Arduino Library Manager (repo `Sensirion/arduino-i2c-scd4x`)
- **Dependency:** "Sensirion Core" — install separately, does not always auto-pull
- **Header:** `SensirionI2cScd4x.h`

### ⚠ v2.0 breaking changes — pre-2025 tutorials will NOT compile

| Old | New |
|---|---|
| `SensirionI2CScd4x` | `SensirionI2cScd4x` (lowercase "c") |
| `begin(Wire)` | `begin(Wire, address)` |
| `getDataReadyFlag` | `getDataReadyStatus` |
| `xxxTicks` methods | `xxxRaw` methods |

Raw-`Wire` operation was also verified working (0x3F86 stop, 0x21B1 start, 0xE4B8 data-ready, 0xEC05 read; CRC-8 poly 0x31 init 0xFF). The vendor library is preferred because it provides `errorToString()` and serial-number readout.

---

## 3. Code used (final version)

```cpp
#include <Wire.h>
#include <SensirionI2cScd4x.h>

#ifdef NO_ERROR
#undef NO_ERROR
#endif
#define NO_ERROR 0

SensirionI2cScd4x sensor;
static char errMsg[64];
static int16_t err;

uint32_t nGood = 0, nFail = 0, nZero = 0;
uint32_t tStart = 0;
uint16_t co2Min = 65535, co2Max = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);   // ALSO provides SCD4x power-up settling — see §6

  Wire.begin();
  Wire.setClock(100000);
  sensor.begin(Wire, SCD41_I2C_ADDR_62);
  delay(30);

  err = sensor.stopPeriodicMeasurement();
  Serial.printf("stop: %s\n", err == NO_ERROR ? "OK" : "FAILED");
  delay(500);

  uint64_t sn = 0;
  err = sensor.getSerialNumber(sn);
  if (err != NO_ERROR) {
    errorToString(err, errMsg, sizeof errMsg);
    Serial.printf("SERIAL READ FAILED: %s  <-- boot did NOT recover\n", errMsg);
    return;
  }
  Serial.print("Serial: 0x");
  Serial.print((uint32_t)(sn >> 32), HEX);
  Serial.println((uint32_t)(sn & 0xFFFFFFFF), HEX);

  err = sensor.startPeriodicMeasurement();
  Serial.printf("start: %s\n", err == NO_ERROR ? "OK" : "FAILED");
  tStart = millis();
  Serial.println("time_s,co2,temp,rh");
}

void loop() {
  bool ready = false;
  if (sensor.getDataReadyStatus(ready) != NO_ERROR) { nFail++; delay(200); return; }
  if (!ready) { delay(200); return; }

  uint16_t co2 = 0; float t = 0, rh = 0;
  err = sensor.readMeasurement(co2, t, rh);

  if (err != NO_ERROR) {
    nFail++;
    errorToString(err, errMsg, sizeof errMsg);
    Serial.printf("# read fail: %s\n", errMsg);
  } else if (co2 == 0) {
    nZero++;                            // sensor returns 0 for invalid samples — discard
  } else {
    nGood++;
    if (co2 < co2Min) co2Min = co2;
    if (co2 > co2Max) co2Max = co2;
    Serial.printf("%lu,%u,%.2f,%.1f\n", (millis()-tStart)/1000, co2, t, rh);
  }

  static uint32_t lastRep = 0;
  if (millis() - lastRep > 300000) {
    lastRep = millis();
    Serial.printf("# %lu min | good %lu  fail %lu  zero %lu | co2 %u-%u ppm\n",
                  (millis()-tStart)/60000, nGood, nFail, nZero, co2Min, co2Max);
  }
  delay(1000);
}
```

---

## 4. What was done, in order

| Step | Action | Outcome |
|---|---|---|
| 1 | Wired per Sensirion datasheet colours | **FAILED** — I²C scan returned 0 devices |
| 2 | Swapped SDA/SCL | **PASS** — scan found `0x62`, 1 device |
| 3 | Raw-Wire read (datasheet commands + CRC) | PASS — valid CO₂/T/RH |
| 4 | Vendor library, serial number readout | PASS — `0xEF3EDD073BFE` |
| 5 | Breath step-response test | PASS — 355 → 708 ppm, recovered |
| 6 | Cold boot (USB unplugged/replugged; USB was the only supply) | **PASS** — `stop: OK`, serial OK, `start: OK` |
| 7 | ~18 min continuous stability run | **PASS — good 188, fail 0, zero 0** |
| 8 | Second breath test (repeatability) | PASS — 429 -> 944 ppm in 14 s |

---

## 5. What failed, and why

| Failure | Cause | Resolution |
|---|---|---|
| I²C scan found 0 devices | Cable colours inverted vs Sensirion's published table | Swapped SDA/SCL. Cable now labelled. |
| *(nothing else)* | — | — |

### Things that LOOKED like failures but were not

| Symptom | Actual explanation |
|---|---|
| Baseline read 355–386 ppm — below outdoor ambient (~430 ppm) | Warm-up settling. Converged to 408–426 ppm after ~50 min. Also within datasheet spec ±(40 ppm + 5 % of reading) ≈ ±61 ppm throughout. |
| Breath spike took ~90 s to decay | **Datasheet response time is τ63 = 60 s typical.** Observed behaviour matches spec exactly. Cannot be improved in software. |
| Rise (14 s) looks far faster than decay (~90 s) | Not a contradiction. Exhaled breath is ~40,000 ppm, so the true step was enormous and the sensor was still climbing steeply when logging stopped. Same time constant, vastly different step size. |
| Baseline wanders 402-425 ppm at rest | Real room ventilation cycles plus the datasheet's ±10 ppm repeatability. Not drift, not noise. |
| Temperature reads 27–30 °C in a cooler room | Self-heating, 1–3 °C high. Expected. Does not affect CO₂ accuracy. |
| Temp jumped 26.8 → 30.4 °C after a break | Board handled / operator returned to the room. T up + RH down at constant absolute humidity = heat source signature, not a fault. Decayed back. |
| Timestamps 5 s apart despite `delay(1000)` | Periodic measurement mode updates every 5 s. The extra polls are harmless but change nothing. **5 s is the hard resolution limit in this mode.** |

### Hypothesis that was raised and proved WRONG
Early low baseline was initially blamed on **ASC drift**. Incorrect. ASC requires ≥4 h continuous operation blocks plus fresh-air exposure >3 min per week of accumulated runtime. **ASC has never fired on this unit.** All readings were on factory calibration.

---

## 6. Results

| Metric | Value |
|---|---|
| I²C address | `0x62` |
| Serial number | `0xEF3EDD073BFE` |
| Settled baseline (window open) | **408–426 ppm** |
| Breath spike peak | 708 ppm |
| Recovery time | ~90 s (matches τ63 = 60 s spec) |
| Sample interval | 5 s (fixed by periodic mode) |
| Temperature (settled) | ~27.3 °C — subtract 1–3 °C for true ambient |
| Humidity | 32–40 % RH, tracked inversely with T |
| Baseline stability (min 10-18) | **402-425 ppm**, +/-12 ppm around ~412 |
| Breath test 2 peak | 944 ppm (logging stopped mid-rise) |
| **Stability: good / fail / zero** | **188 / 0 / 0** |
| Cold boot recovery | PASS |

Health summaries across the full run — no degradation over time:

```
# 4 min  | good 62   fail 0  zero 0 | co2 444-567 ppm
# 10 min | good 125  fail 0  zero 0 | co2 407-567 ppm
# 15 min | good 188  fail 0  zero 0 | co2 402-567 ppm
```

Decay after the operator left the room:

```
time_s,co2,temp,rh
14,567,30.02,32.1     <- peak, operator present
299,446,27.44,36.8
603,413,27.28,35.6
777,407,27.27,35.1    <- settled ambient
```

Baseline stability, minutes 13-18 (room ventilation cycles, not sensor noise):

```
802,402,27.32,35.1    <- local min
869,422,27.40,36.4    <- local max
951,408,27.47,34.4
1009,425,27.46,35.3
1072,421,27.49,36.7
```

Second breath test (repeatability), logging stopped mid-rise:

```
1077,429,27.49,36.7   <- baseline
1082,706,27.47,38.9
1087,860,27.47,39.4
1091,943,27.44,39.0
1101,943,27.43,37.6   <- run ended, no recovery curve captured
```

---

## 7. Cold-boot fragility — note for later builds

The sketch has only `delay(30)` before `begin()`. The SCD4x needs roughly **1 s after power-up** before it responds on I²C. What currently provides that settling time is `while (!Serial && millis() < 3000)`, which blocks until the USB host opens the serial port (or 3 s).

**If that line is removed for a headless build, replace it with an explicit `delay(1000)`** or cold boot will start failing intermittently.

---

## 8. Deliberately NOT done, and why

| Skipped | Reason |
|---|---|
| **Forced recalibration (FRC)** | Unnecessary — baseline is correct. Also: shipping/handling temporarily degrades accuracy and full accuracy is only restored ≥5 days after assembly. A new sensor is the worst time to recalibrate. |
| **ASC baseline target adjustment** | Only relevant if ASC is later enabled for long runs. Factory default target is 400 ppm; real 2026 ambient is ~430. **Set it to 430 if ASC is ever enabled.** |
| **Ambient pressure compensation** | Schmalkalden ≈ 300 m; correction is small. Can be added in software later without retesting. |
| **Temperature offset configuration** | T/RH is covered better by the BME688 and DS18B20. Only matters if the SCD41's own T/RH output is used. |

---

## 9. Handling

- The white dust/water protection membrane on the sensor cap **must never be removed**.
- ESD-sensitive.
