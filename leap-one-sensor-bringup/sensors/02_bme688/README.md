# 02 — BME688 (Temp / Pressure / Humidity / Gas)

**SparkFun SEN-19096** · I²C `0x76` · 3.3 V · ⏳ **NOT STARTED**

---

## 🔴 BEFORE YOU DO ANYTHING

### 1. DO NOT TOUCH THE METAL CAP
Skin oils contaminate the gas element. **SparkFun states there is no known decontamination procedure.** This is permanent. Handle by PCB edges only.

### 2. 48-HOUR BURN-IN REQUIRED
- **First use:** minimum **48 h powered** before gas data means anything
- **Every later use:** **30 min warm-up** from cold
- Burn-in = just leave it powered. No special sketch.
- **T / P / RH are valid immediately** — those need no burn-in

**Start the burn-in first, test other sensors while it runs.**

---

## Wire it

| Signal | Teensy 4.1 |
|---|---|
| SDA | 18 |
| SCL | 19 |
| VCC | **3.3V** |
| GND | GND |

Shares the bus with the SCD41 (`0x62`). Board has its own 2.2 kΩ pull-ups — this strengthens the bus.

> **Address: BME688 = `0x76`.** (BME680 = `0x77` — opposite default. Easy to get wrong from BME680 docs.) **Run the I²C scanner first.**

> **Placement:** keep far from the MQ-4 / MQ-137. Their heaters will corrupt T and RH readings.

## Run it

**Library:** `BME680` by **SV-Zanshin** (this is what SparkFun's own hookup guide uses)

**Start with their example, not a hand-written sketch:**
```
File > Examples > BME680 > I2CDemo
```
Serial monitor @ 115200. Prints T, humidity, pressure, altitude, raw gas every 5 s.

Optional — pin the address:
```cpp
BME680.begin(I2C_STANDARD_MODE, 0x76)
```

### Other libraries
| Library | For |
|---|---|
| SV-Zanshin BME680 | **Start here.** TPH + raw gas resistance |
| Bosch-BME68x-Library | Heater profiles, parallel mode |
| Bosch-BSEC2-Library | IAQ index — ⚠️ **only works on some ESP32s, likely NOT Teensy** |

---

## Calibration

**TPH:** none needed. Factory calibrated.

**Gas:** cannot be calibrated in any absolute sense. Raw resistance has no units. Procedure is:
1. Complete 48 h burn-in
2. Warm up 30 min
3. **Record the stable baseline resistance** — that's your reference
4. Everything after is judged as a *change* from that baseline

**Temperature offset:** the gas hot plate's residual heat skews T upward. Measure the average deviation against a known reference and subtract it in software.

---

## Expected readings

| Quantity | Expected |
|---|---|
| Temperature | Within 1–2 °C of room. Should read **lower** than the SCD41. |
| Humidity | Plausible, tracks inversely with T |
| Pressure | 1000–1015 hPa (Schmalkalden ≈ 300 m) |
| Gas resistance | Tens to hundreds of kΩ. **LOWER = MORE GAS.** |

---

## Test plan

### Phase A — TPH (today)
1. I²C scan → `0x76` appears
2. Upload I2CDemo, check init
3. T, RH, pressure sanity
4. Cross-check T/RH against SCD41 — should agree on *direction* of change
5. Cold boot

### Phase B — gas (after 48 h)
6. 30 min warm-up
7. Record stable baseline resistance
8. **Alcohol wipe or marker near the sensor** → resistance should **DROP sharply**
9. Remove source → should recover toward baseline
10. 1 h stability

---

## Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| Not found at 0x77 | BME688 defaults to **0x76** | Scan. BME680 docs will mislead you. |
| Gas readings meaningless | Burn-in incomplete | 48 h first use, 30 min every time after |
| Gas drifts down after power-on | **Not a fault** | Normal. Wait for it to stabilise. |
| Gas resistance ≠ air quality | Correct | Raw ohms have no units. IAQ needs BSEC2. |
| T reads high | Hot plate residual heat | Characterise the offset, subtract it |
| T/RH wrong once MQ sensors added | Heater interference | Physical separation required |

---

## Don't

- Touch the metal cap (irreversible)
- Report raw gas resistance as "air quality"
- Trust gas data before burn-in completes
- Plan around BSEC2/IAQ without verifying Teensy support first

Full details: [`REPORT.md`](REPORT.md)
