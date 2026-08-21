# 04 — SEN0244 (TDS / EC)

**DFRobot SEN0244** · Analog · 3.3 V · 🔶 **PARTIAL** — salt test pending

---

## Wire it

Probe (2-pin white XH) → 2-pin socket on the signal board. Only fits one way.

| Cable | Signal | Teensy 4.1 |
|---|---|---|
| BLACK | GND | GND |
| RED | VCC | **3.3V** |
| BLUE | AOUT | **A1 (pin 15)** |

Output caps at 2.3 V — **inherently Teensy-safe, no divider ever needed.**

## Run it

**Library:** none. Analog + arithmetic.

```
firmware/04_sen0244_tds/04_sen0244_tds.ino
```

Output: `raw,volts,tds_ppm`

> ⚠️ **`VREF` MUST equal the actual supply voltage.** The board's excitation scales with VCC, so volts-per-ppm scales too. DFRobot's example says `5.0` because they use an Uno. **Ours must be `3.3`** or every reading is ~1.5× off.

---

## Calibration

### Zero — already good

Dry probe in air reads ~4 counts / 1.4 ppm. Essentially perfect. No zeroing needed.

### Absolute accuracy — BLOCKED

Needs a **conductivity standard solution (1413 µS/cm)**. Not in our BOM. Until then, treat readings as relative.

### Temperature compensation — BLOCKED on DS18B20

Conductivity changes **~2% per °C**. The probe has no temperature sensor, so the code hardcodes 25 °C:

```cpp
#define WATER_TEMP_C 25.0   // TODO: feed live from DS18B20
```

Real tap water here is ~18–20 °C, so our readings are **~10% low**. Once the DS18B20 works, wire it into this.

---

## Expected readings

| Condition | ppm | Notes |
|---|---|---|
| Dry air | ~1–2 | Our zero |
| Distilled water | <10 | |
| Tap water (Schmalkalden) | **~120** | Soft water. Measured. |
| Hard tap water | 300–500 | |
| Salted water | rises fast | |
| Heavily salted | **flatlines ~1000** | Op-amp ceiling, **not a fault** |

`EC (µS/cm) ≈ ppm × 2`

---

## Test procedure

The wet/dry test alone proves nothing — the soil sensor does that too. **The salt test is the real one.**

1. Dry in air → ~1 ppm
2. Tap water → ~120 ppm
3. **Dissolve a pinch of salt, stir well** → should climb sharply
4. More salt → keeps climbing, then flatlines ~1000
5. **Rinse probe, back to plain water** → should return near 120

Steps 3 and 5 are what prove it measures *conductivity* rather than *presence of water*.

---

## ⚠️ CANNOT BE USED DIRECTLY IN SOIL

Do not push this probe into soil. Two reasons:

1. **Two-electrode probe.** In soil the reading is dominated by contact resistance — how firmly soil packs against the metal — not by salinity. Proper in-situ soil EC needs 4-electrode.
2. **Wrong calibration.** The polynomial maps voltage → dissolved solids *in water*. Soil is solids + water + air.

### For soil salinity: 1:5 extract method

1. Air-dry the soil sample, break up clumps
2. **20 g soil + 100 mL DISTILLED water** (1:5 by weight)
3. Shake or stir **~30 min**
4. Settle, or filter through coffee filter paper
5. Measure the **clear supernatant**

Typical potting mix: 200–800 µS/cm (~100–400 ppm on our display). Much higher = over-fertilised or salt buildup.

> **Distilled water matters.** Tap water is already ~120 ppm — you'd be measuring the water supply.

> For unattended in-situ soil EC this is the wrong sensor class. That needs RS485 4-electrode (DFRobot SEN0601 / SEN0604).

---

## Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| ppm ~1.5× too high | `VREF` set to 5.0 | Set to 3.3 to match the supply |
| Reads low | Air bubble between pins | Tap the probe |
| Reads low | Partial immersion | Fully submerge the pins, keep the cable joint dry |
| Won't go above 1000 | **Not a fault** | Op-amp saturation at 2.3 V. Dilute the sample. |
| Drifts while measuring | Probe reaching water temp | Wait ~10 s |
| Doesn't come back down | Probe not rinsed | Rinse and dry between samples |
| Multimeter shows nothing across pins | **Not a fault** | Excitation is AC (anti-polarisation). DC tells you nothing. |
| Disagrees with a TDS pen | Expected | ±10% FS = ±100 ppm. Neither is necessarily wrong. |

---

## Measured (2026-08-10)

| | |
|---|---|
| Zero (air) | 4–5 counts / 0.003 V / 1.4 ppm |
| Noise (air) | 2–7 counts |
| Tap water | ~370 counts / 0.298 V / **118 ppm** |
| Response | effectively instant (one sample) |

## Still to do

- [ ] Salt test (steps 3–5 above)
- [ ] Saturation confirmation
- [ ] Recovery after rinse
- [ ] Temperature compensation via DS18B20
- [ ] Conductivity standard for absolute accuracy

---

## Don't

- Use above **55 °C** — damages the probe
- Push it into soil
- Trust absolute ppm without a conductivity standard
