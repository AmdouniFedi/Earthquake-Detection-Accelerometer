# Earthquake Detection System Using Accelerometer (Arduino)

This project detects vibrations using a 3-axis analog accelerometer (such as ADXL335 or MMA7361) and triggers an alarm when unusual ground motion is detected. A 16x2 LCD shows live X, Y, Z values, and a buzzer + LED provide an alert signal.

---

## Features
- Automatic self-calibration at startup
- Real-time vibration monitoring across 3 axes
- Buzzer & LED alert when vibration exceeds threshold
- LCD live sensor value display
- Serial monitor output for analysis/logging

---

## Hardware Requirements

| Component | Quantity | Notes |
|----------|----------|-------|
| Arduino Uno / Nano | 1 | Microcontroller board |
| ADXL335 / MMA7361 / Analog Accelerometer | 1 | 3-axis analog type |
| 16x2 LCD (Parallel) | 1 | Uses `LiquidCrystal` library |
| Piezo Buzzer | 1 | Alarm output |
| LED (Status/Alert) | 2 | One for stable mode, one for alert |
| Resistor 220Ω | 2 | For LEDs |
| Jumper Wires | — | Connections |

---

## Pin Connections

| Arduino Pin | Component |
|------------|-----------|
| A0 | Accelerometer X output |
| A1 | Accelerometer Y output |
| A2 | Accelerometer Z output |
| 7, 6, 5, 4, 3, 2 | LCD RS, E, D4, D5, D6, D7 |
| 12 | Buzzer |
| 13 | Alert LED |
| 8 | Status LED |
| AREF | Connect to 3.3V (IMPORTANT) |

**Important:**  
This project uses `analogReference(EXTERNAL)` which means **you must connect AREF → 3.3V**.  
If you connect 3.3V to AREF **and remove that line**, you can damage your Arduino.

---

## How It Works

1. The system runs a **calibration phase** at startup:
   - It collects 50 samples of X, Y, Z axis readings.
   - It averages them to determine a stable baseline value.

2. During operation:
   - Each new reading is compared to the baseline.
   - If the change in any axis exceeds the preset threshold, an alarm is triggered.
   - The buzzer and alert LED will activate.
   - After a set time (`buzzerDuration`), the alarm automatically stops.

---


