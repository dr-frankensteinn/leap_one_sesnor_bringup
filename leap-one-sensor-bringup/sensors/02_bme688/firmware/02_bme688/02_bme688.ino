/*
 * 02_bme688 — SparkFun SEN-19096 (Bosch BME688)
 * Board: Teensy 4.1 | STATUS: NOT YET TESTED
 *
 * !!!!! 48-HOUR BURN-IN REQUIRED BEFORE GAS DATA IS VALID !!!!!
 *   - First use:        minimum 48 h powered
 *   - Every later use:  30 min warm-up before gas data is valid
 *   - Burn-in = just leave it powered. No special sketch.
 *   - T / P / RH are valid IMMEDIATELY — no burn-in needed for those.
 *
 * !! DO NOT TOUCH THE METAL CAP. Skin oils contaminate the gas element.
 *    SparkFun states there is no known decontamination procedure.
 *    This is irreversible. Handle by PCB edges only.
 *
 * LIBRARY — SparkFun's hookup guide uses:
 *     "BME680" by SV-Zanshin  (Library Manager)
 *     Example: File > Examples > BME680 > I2CDemo
 *
 *   Other options:
 *     Bosch-BME68x-Library  — heater profiles, parallel mode
 *     Bosch-BSEC2-Library   — IAQ index. NOTE: BSEC2 is only compatible
 *                             with some ESP32 MCUs. Likely UNUSABLE on
 *                             Teensy 4.1 — verify before planning on IAQ.
 *
 * !! ADDRESS: BME688 defaults to 0x76. (BME680 defaults to 0x77 —
 *    opposite. Easy to get wrong from BME680 docs.) Run 00_i2c_scan first.
 *
 * WIRING:
 *   SDA -> pin 18
 *   SCL -> pin 19
 *   VCC -> 3.3V
 *   GND -> GND
 * Board carries its own 2.2k I2C pull-ups — this strengthens the bus.
 * Shares the bus with the SCD41 (0x62) without conflict.
 *
 * PLACEMENT: keep far from the MQ-4 / MQ-137 gas sensors. Their heaters
 * will corrupt BME688 temperature and humidity readings.
 *
 * ------------------------------------------------------------------
 * START WITH SPARKFUN'S OWN EXAMPLE, NOT A HAND-WRITTEN SKETCH:
 *     File > Examples > BME680 > I2CDemo
 *     Serial monitor @ 115200
 * Optional: pin the address explicitly —
 *     BME680.begin(I2C_STANDARD_MODE)  ->  BME680.begin(I2C_STANDARD_MODE, 0x76)
 * ------------------------------------------------------------------
 *
 * WHAT TO EXPECT
 *   Temperature   within 1-2 C of room; should read LOWER than the SCD41
 *   Humidity      plausible; tracks inversely with T
 *   Pressure      ~1000-1015 hPa (Schmalkalden ~300 m)
 *   Gas           LOWER RESISTANCE = HIGHER GAS CONCENTRATION.
 *                 Absolute ohms are meaningless — only CHANGES matter.
 *                 Drifts downward for minutes after power-on (normal).
 *                 Raw resistance is NOT an air quality index.
 *
 * TEMPERATURE SKEW: the gas hot plate's residual heat skews the T
 * reading. Heating starts after T/P/H completes, so subsequent samples
 * are affected. Characterise the average offset and subtract it.
 *
 * TEST PLAN
 *   Phase A (today):    I2C scan, init, T/P/H sanity, cross-check vs
 *                       SCD41, cold boot
 *   Phase B (after 48h): 30 min warm-up, record stable baseline
 *                       resistance, alcohol wipe near sensor -> resistance
 *                       should DROP sharply, then recover. 1 h stability.
 *
 * See docs/02_BME688_report.md
 */

#error "Use File > Examples > BME680 > I2CDemo for bring-up. See header. Delete this line once a project-specific sketch is written."
