# 08 — MQ-4 (Methane / CH₄)

**DFRobot SEN0129 Gravity** · Analog · **5 V** · ⛔ **BLOCKED — divider + 5 V ≥2 A + 48 h burn-in**

---

## 🔴 DANGER — DO NOT CONNECT DIRECTLY

**Output 0–5 V.** 10 kΩ/10 kΩ divider mandatory → A6 (pin 20).

## 🔴 POWER

**Heater draws ~150 mA.** This cannot come from the Teensy. External 5 V supply, and it must be sized for both MQ sensors plus turbidity plus ORP (~355 mA total on the 5 V rail).

**Runs hot.** Keep physically away from the BME688 — heater interference will corrupt its T/RH readings.

## Wire it

| Signal | |
|---|---|
| GND | GND |
| VCC | **5 V external** |
| AOUT | divider → A6 (pin 20) |

## ⚠️ BURN-IN: 24–48 HOURS

Same physics as the BME688 — it's a metal-oxide (MOX) sensor. The sensing film's surface must stabilise before readings mean anything.

- **First use:** 24–48 h powered
- **Every power-up after:** 2–3 min warm-up

**Burn in the MQ-4, MQ-137 and BME688 simultaneously** rather than sequentially — otherwise it's six days instead of two.

## Calibration

DFRobot recommends calibrating at **5000 ppm CH₄ in air**. Not practical or safe without gas standards.

**Treat this as a qualitative leak detector**, not a quantitative instrument. Record a clean-air baseline after warm-up, then judge changes against it.

Sensitivity is adjustable via the onboard potentiometer. Load resistor RL typically 20 kΩ (range 10–47 kΩ).

## Expected

Clean air → stable baseline. Butane lighter (unlit, brief) held near → sharp response. Recovery takes tens of seconds.

## Don't

- Power from the Teensy
- Trust readings before burn-in
- Place near the BME688
- Expect real ppm figures without gas standards
