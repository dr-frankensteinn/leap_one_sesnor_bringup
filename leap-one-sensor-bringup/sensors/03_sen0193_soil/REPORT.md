# Sensor 03 — DFRobot SEN0193 (Capacitive Soil Moisture)

**Status: PASS — calibrated, characterised**
**Tested:** 10 August 2026, Schmalkalden DE
**MCU:** Teensy 4.1, Arduino IDE 2.x

---

## 1. Wiring

| Gravity cable | Signal | Teensy 4.1 |
|---|---|---|
| Black | GND | GND |
| Red | VCC | **3.3V** |
| Blue | AOUT | **A0 (pin 14)** |

### Why 3.3 V, not 5 V
DFRobot specs output as 0–3.0 V at 5 V supply. That is a *typical* figure, not a guaranteed maximum, and Teensy analog inputs are not 5 V tolerant. **At 3.3 V the output physically cannot exceed the rail** — no divider needed, no risk.

Range is not meaningfully lost: the measured span is 1300 counts at 12-bit, five times the ~260-count span in DFRobot's 10-bit/5 V example.

### Board specs
- Operating voltage 3.3–5.5 V (onboard regulator)
- Operating current ~5 mA
- Interface PH2.0-3P
- Corrosion-resistant coating (capacitive, not resistive — no exposed electrodes)

---

## 2. Software

**No library exists or is needed.** DFRobot ships no code library for this part — their wiki example is a bare `analogRead()` print. The GitHub repo under this SKU contains the datasheet and board SVGs only.

```cpp
#define SOIL_PIN A0

#define AIR_VALUE   3090    // measured, this unit, 3.3 V, 12-bit
#define WATER_VALUE 1790    // measured, this unit, 3.3 V, 12-bit

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);
  analogReadResolution(12);
  analogReadAveraging(16);
  analogRead(SOIL_PIN);            // discard first conversion — see §5
  Serial.println("raw,volts,moisture_pct");
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  float v   = raw * 3.3 / 4095.0;
  float pct = (AIR_VALUE - raw) * 100.0 / (AIR_VALUE - WATER_VALUE);
  Serial.printf("%d,%.3f,%.1f\n", raw, v, pct);
  delay(500);
}
```

Differences from DFRobot's example: 12-bit resolution and 16× hardware averaging (their Uno-targeted code could do neither), plus the first-sample discard.

---

## 3. Calibration — MEASURED

| Endpoint | Raw (12-bit) | Volts |
|---|---|---|
| **AIR_VALUE** (dry, open air) | **3090** | 2.490 |
| **WATER_VALUE** (in water, to the line) | **1790** | 1.441 |
| **Span** | **1300 counts** | 1.05 V |

**The relationship is INVERSE — the value goes DOWN as moisture goes UP.** DFRobot's own docs describe this as an inverse ratio. Air gives the *higher* number.

> **Do not use DFRobot's example values (520 air / 260 water).** Those are 10-bit at 5 V on an Arduino. Both the resolution and the supply differ here. Every unit needs its own calibration anyway.

### Session-to-session variation
Air baseline measured **3080** in the first session and **3090** in the second — 10 counts, 0.8 % of span. Acceptable, but re-take the air value at the start of any session where absolute accuracy matters.

---

## 4. Results

### Noise
| Condition | Spread | % of span |
|---|---|---|
| Stable air | 3065–3086 (±10) | <1 % |
| In water | 1786–1790 (±2) | 0.15 % |
| In soil (settled) | 2066–2078 (±6) | 0.5 % |

Water is quietest because it is a uniform dielectric. Air and soil have structure.

### Repeatability
Two separate water immersions: **1788** and **1809** — 21 counts apart, **1.6 % of full scale**. Good.

### Soil test — potted plant

| Insertion | Settled raw | Moisture % |
|---|---|---|
| Half depth | ~2420 | 51 % — **INVALID, see below** |
| Full, to the line | **~2074** | **78 %** |

78 % is wet but plausible for a recently watered houseplant, and sits properly inside the calibrated range. **Pass.**

---

## 5. What was learned / what to watch

### ⚠ INSERTION DEPTH IS THE DOMINANT ERROR SOURCE
The probe senses along the **whole exposed length of the fork**. Half-inserted, part of the sensing area is still in air, and the output is a weighted blend of soil and air — not a soil measurement.

Evidence: air 3090, full-insertion 2074 → midpoint 2582. Half-insertion measured ~2420, i.e. roughly the midpoint (remainder explained by deeper soil being wetter).

**Depth must be identical every time or readings are not comparable.** Mark the shaft or build a fixed-depth mount. This matters more than ADC resolution, averaging, or anything in software.

### Settling takes 1–2 minutes, not 30 seconds
In the half-insertion run the value drifted **2457 → 2365 over ~65 s and was still moving.** Soil compacts against the faces and surface moisture equilibrates. **Take the reading only once consecutive samples stop trending.**

### First sample after reset is invalid
The first reading of the session was **3568** — above the air baseline and physically impossible. ADC first-conversion artifact. **Discard it** (handled in the sketch above).

### A damp probe reads as moisture
After removal from water, air settled at **3077–3081 instead of 3090**. Residual surface moisture. **Dry the probe thoroughly before any air/calibration reading**, or the whole calibration shifts.

### Your hand is a dielectric
Numerous dips to 2300–2900 during air readings were the operator's hand approaching the probe. Capacitive sensing responds to any nearby dielectric, and skin is a good one. **Let go and step back before trusting a reading.**

---

## 6. Handling

- **Never submerge past the marked line.** The most-reported failure for this board is water wicking up the exposed traces above the coating. Dry before storage.
- **Insert into loose soil or pre-made slot.** Do not force — bending cracks the coating, and a cracked coating admits water.
- **Firm the soil against both faces.** Air gaps read falsely dry.
- **Rinse and dry after use in fertilised soil.** Salt residue on the surface causes drift over time.

---

## 7. Open items

- [ ] Fixed-depth mount or shaft depth mark — required before any comparative soil measurements
- [ ] Long-run stability (>1 h) not yet tested
- [ ] Cold-boot recovery not yet tested (trivially likely to pass — pure analog, no state)
