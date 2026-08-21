# 07 — SEN0189 (Turbidity)

**DFRobot SEN0189** · Analog · **5 V** · ⛔ **BLOCKED — needs divider + 5 V supply**

---

## 🔴 DANGER — DO NOT CONNECT DIRECTLY

**Output 0–4.5 V. Teensy pins die above 3.3 V.** 10 kΩ/10 kΩ divider mandatory → A3 (pin 17).

## Wire it

| Signal | |
|---|---|
| GND | GND |
| VCC | **5 V external** |
| OUT | divider → A3 (pin 17) |

40 mA max draw. Has a D/A switch — use **analog** mode. (Digital mode uses an onboard threshold pot.)

## Run it

**Library:** none.

```cpp
float v = (analogRead(A3) * 3.3 / 4095.0) * 2.0;   // 2.0 = divider factor
```

## ⚠️ INVERSE relationship

**Voltage goes DOWN as water gets murkier.** Clear water = high voltage.

| Water | V_board |
|---|---|
| Pure (<0.5 NTU) | ~4.1 ±0.3 V |
| Slightly cloudy | 3–4 V |
| Murky | <3 V |

## Calibration

Two-point:
1. **Distilled/clear water** → record V (this is 0 NTU)
2. **Known turbidity standard** → not in BOM

Without a standard, this is relative only. A crude second point: a measured amount of milk or kaolin in a fixed water volume — repeatable but not traceable.

Response time <500 ms.

## 🔴 The top of the probe is NOT waterproof

Only the sensing end goes in liquid. Keep the electronics dry.

## Identifying the probe

Black plastic body with a **slot**, IR emitter and receiver facing each other across it.

## Troubleshooting

| Symptom | Cause |
|---|---|
| Reads high in dirty water | **Not a fault** — relationship is inverse |
| Erratic readings | Bubbles in the optical path, or ambient light |
| No response | Check the D/A switch is on analog |
