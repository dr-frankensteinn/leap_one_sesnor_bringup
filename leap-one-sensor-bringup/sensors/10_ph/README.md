# 10 — pH Probe

**DFRobot — SKU UNKNOWN** · ⛔ **BLOCKED — identify the board first**

---

## 🔴 DO NOT WIRE UNTIL THE SKU IS CONFIRMED

DFRobot sells at least six pH products and **they differ on supply voltage and output swing** — the two things that kill a Teensy.

| SKU | Supply | Output | Direct to Teensy? |
|---|---|---|---|
| SEN0161 (V1) | 5 V | up to ~5 V | ❌ divider required |
| **SEN0161-V2** | 3.3–5.5 V | 0–3.0 V | ✅ at 3.3 V |
| SEN0169 / -V2 (PRO) | 5 V | — | ❌ divider |
| SEN0249 (spear tip) | ? | ? | check |
| SEN0602 / SEN0708 | RS485 | Modbus | different wiring entirely |

**Find the SKU** on the signal board silkscreen or the packaging.

## Identifying the probe vs ORP

Both have BNC connectors and glass bodies.

| | pH | ORP |
|---|---|---|
| Tip | rounded **glass bulb** | **platinum** |
| Board | labelled pH | has a **calibration button** |

## ⚠️ Check the probe is still alive

**pH probes are consumables.** The glass membrane must stay hydrated. If this has been in a team drawer stored dry, it may be dead — or need **days of soaking in storage solution** to recover.

**Test this early.** Don't discover it the week before competition.

## Calibration — we have the solutions

The **Measury pH buffer set** is for this sensor. Two-point calibration, typically **pH 4.00 and pH 7.00**.

(This is also why the buffer set is NOT a mis-buy — but note it will **not** calibrate the ORP probe, which needs Zobell standard.)

## Procedure once identified

1. Confirm SKU and supply voltage
2. Confirm output swing — fit a divider if it can exceed 3.3 V
3. Soak the probe if it's been stored dry
4. Two-point calibrate with pH 4 and pH 7 buffers
5. Rinse with distilled water between buffers — **do not wipe the bulb**

## Don't

- Wire it before confirming the SKU
- Let the probe dry out
- Wipe the glass bulb (rubs off the hydrated gel layer)
- Store in distilled water — use storage solution
