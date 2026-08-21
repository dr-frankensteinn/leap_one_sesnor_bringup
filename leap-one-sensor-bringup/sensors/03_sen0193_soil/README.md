# 03 — SEN0193 (Capacitive Soil Moisture)

**DFRobot SEN0193** · Analog · 3.3 V · ✅ **PASS**

---

## Wire it

| Cable | Signal | Teensy 4.1 |
|---|---|---|
| BLACK | GND | GND |
| RED | VCC | **3.3V** |
| BLUE | AOUT | **A0 (pin 14)** |

> **Why 3.3 V and not 5 V:** DFRobot specs 0–3.0 V output at 5 V — that's *typical*, not a guaranteed max, and Teensy pins die above 3.3 V. At 3.3 V it physically can't exceed the rail. No divider needed.

## Run it

**Library:** none. It's a plain analog voltage.

```
firmware/03_sen0193_soil/03_sen0193_soil.ino
```

Output: `raw,volts,moisture_pct`

---

## ⚠️ CALIBRATION REQUIRED — per unit, per session

**The relationship is INVERSE. Air = HIGH number. Water = LOW number.**

### Procedure

1. **Probe bone dry, held in open air.** Let go of it — your hand affects the reading. Record the raw value → this is `AIR_VALUE` (0%)
2. **Probe in a glass of water, up to but NOT past the line.** Record → `WATER_VALUE` (100%)
3. Put both numbers at the top of the sketch

```cpp
#define AIR_VALUE   3090
#define WATER_VALUE 1790
```

### Our measured values (this unit, 3.3 V, 12-bit)

| | Raw | Volts |
|---|---|---|
| Air | **3090** | 2.490 |
| Water | **1790** | 1.441 |
| Span | 1300 counts | 1.05 V |

> **Do NOT use DFRobot's example values (520/260).** Those are 10-bit at 5 V on an Arduino. Completely different scale.

> **Re-take the air value at the start of each session** if accuracy matters. Ours drifted 3080 → 3090 between sessions (0.8% of span).

---

## ⚠️ THE #1 ERROR: INSERTION DEPTH

**The probe senses along its ENTIRE exposed length.** Half-inserted, half the sensing area is still in air — you get a blend, not a soil reading.

Proof from our data: air 3090, fully-inserted 2074. Half-inserted read **2420** ≈ the midpoint. That 350-count difference was *depth*, not moisture.

**→ Mark the shaft. Or build a fixed-depth mount. Every reading must be at the same depth or they aren't comparable.**

This matters more than ADC resolution, averaging, or anything in software.

---

## Expected readings

| Condition | Raw (this unit) | % |
|---|---|---|
| Dry air | ~3090 | 0% |
| Dry soil | ~2700–2900 | 15–30% |
| Normal watered plant | ~2100–2500 | 45–75% |
| Just watered / saturated | ~1900–2100 | 75–90% |
| Water | ~1790 | 100% |

**Any soil reading must land INSIDE the air/water range.** Outside means something's wrong with the setup.

---

## Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| Value goes UP when wet | **Not a fault** | The relationship is inverse. Air is the high number. |
| Readings drift for a minute | Normal settling | Soil takes **1–2 min**, not 30 s. Wait until consecutive samples stop trending. |
| First reading is impossibly high | ADC first-conversion artifact | Sketch discards it. Ours read 3568 — above the air baseline. |
| Random dips of 300–700 counts | **Your hand** | Skin is a dielectric. Let go and step back before reading. |
| Air reading lower than calibration | **Probe is damp** | Dry it thoroughly. A wet probe reads as moisture and shifts everything. |
| Reads dry in obviously wet soil | Air gap | Firm the soil against both faces of the probe. |
| Readings drift over weeks | Salt residue | Rinse and dry after fertilised soil. |

---

## Measured (2026-08-10)

| | |
|---|---|
| Noise (air) | ±10 counts (<1% of span) |
| Noise (water) | ±2 counts (0.15%) |
| Repeatability | 21 counts between immersions (1.6% FS) |
| Potted plant | 2074 raw = 78% |

Full details: [`REPORT.md`](REPORT.md)

---

## Don't

- **Submerge past the marked line** — water wicks up the exposed traces and kills the board. This is the most common way these die.
- Force it into hard soil — bending cracks the coating, and a cracked coating lets water in
- Store it wet

---

## Note on what this measures

Output is **% of our calibration range**, not volumetric water content. For real VWC you'd need gravimetric calibration (weigh soil wet → oven dry → weigh again) per soil type. Fine for relative monitoring; not an absolute number.
