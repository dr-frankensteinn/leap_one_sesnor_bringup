# 06 — SEN0165 (ORP / Redox Potential)

**DFRobot SEN0165** · Analog · **5 V** · ⛔ **BLOCKED — needs divider + 5 V supply**

---

## 🔴 DANGER — DO NOT CONNECT DIRECTLY

**Output swings 0–4.0 V. Teensy analog pins die above 3.3 V.**

A 10 kΩ/10 kΩ divider is **mandatory**:

```
A (0-4.0V) ──[10k]──┬──── Teensy A2 (pin 16)
                    │
                  [10k]
                    │
                  [100nF]
                    │
                   GND
```

The 100 nF is because 5 kΩ source impedance is high for the Teensy's SAR ADC sampling cap.

> **A level shifter will NOT work here.** BSS138/TXS0108-type parts are digital logic translators. Analog through one gives a distorted mess.

## Wire it

| Board pin | Signal |
|---|---|
| `−` | GND |
| `+` | **5 V** (external supply, not Teensy) |
| `A` | analog out → divider → A2 |

**5.00 V required.** This board cannot run at 3.3 V, and DFRobot specifies that measurement accuracy scales with supply precision. USB 5 V sags and is noisy — use the bench supply for real measurements.

## Run it

**Library:** none. Analog.

```cpp
#define DIV_FACTOR 2.0    // 10k/10k
float vBoard = (analogRead(A2) * 3.3 / 4095.0) * DIV_FACTOR;
int orp_mV = 2000 - (1000 * vBoard);
```

## Transfer function

`ORP_mV = 2000 − 1000 × V_board`

| ORP | V_board | After divider |
|---|---|---|
| +2000 mV | 0.0 V | 0.0 V |
| 0 mV | 2.0 V | 1.0 V |
| −1300 mV | 3.3 V | 1.65 V |
| −2000 mV | 4.0 V | 2.0 V |

## ⚠️ Calibration — BLOCKED

Needs **ORP standard solution (Zobell)**. **The pH buffer set will NOT work — different chemistry.** Not yet ordered.

## Expected

| Sample | ORP |
|---|---|
| Tap water | +200 to +600 mV |
| Chlorinated pool | +650 to +750 mV |
| Anaerobic / reducing | negative |

## 🔴 HARD WARNING

**Do not press the calibration button while the probe is connected.** DFRobot states this can damage the probe.

## Identifying the probe

Glass body, **platinum tip**, **BNC connector**. (The pH probe also has BNC but a rounded glass bulb. The board silkscreen is the reliable tell.)

## Don't

- Connect without the divider
- Run from USB 5 V for real measurements
- Press the cal button with the probe attached
- Let the probe dry out — glass electrodes are consumables
