# 09 — MQ-137 (Ammonia / NH₃)

**Soldered 333113** · ⛔ **BLOCKED — SPECIFICATIONS UNVERIFIED**

---

## 🔴 DO NOT WIRE THIS SENSOR

**The datasheet for this specific board has not been located.**

Everything below is inference from *generic* MQ-137 modules and is **not safe to wire from**:

- 5 V heater *[unverified]*
- Analog output 0–5 V *[unverified]*
- ~150 mA heater draw *[unverified]*
- Divider required → A7 (pin 21) *[assumed]*

**A wrong pin assignment on a 3.3 V-only MCU destroys the Teensy.**

## To unblock

1. Find the Soldered 333113 product page or datasheet, **or**
2. Photograph the board silkscreen and identify the pins directly

Then fill in this file properly.

## What is likely true

It's a MOX sensor like the MQ-4, so:
- 24–48 h burn-in almost certainly required
- Runs hot — keep away from the BME688
- Qualitative, not quantitative, without NH₃ standards
- Needs the 5 V rail and a divider

But **"likely" is not good enough to wire from.**
