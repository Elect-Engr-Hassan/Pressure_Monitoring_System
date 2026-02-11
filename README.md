
# 📌 Arduino Pressure Monitoring System

## 📖 Overview

This project implements a complete **pressure monitoring system** using the **DFRobot MPX5700 I2C Pressure Sensor** and a **DFRobot I2C LCD Display** with manual calibration control using push buttons.

The system reads pressure in **kPa**, converts it to **PSI**, applies a calibration multiplier, and displays the final pressure value in **LBS** on an LCD screen.

---

## 🛠 Hardware Components

* Arduino Uno / Mega
* DFRobot MPX5700 I2C Pressure Sensor
* DFRobot I2C LCD Display (0x2C)
* 2x Push Buttons (Increase / Decrease)
* Jumper Wires

---

## ⚙ Features

* ✅ Real-time pressure monitoring
* ✅ kPa to PSI conversion
* ✅ Adjustable calibration multiplier
* ✅ Manual pressure adjustment using buttons
* ✅ Software debounce implementation
* ✅ LCD-based user interface
* ✅ I2C communication for sensor and display

---

## 📐 System Working Principle

1. The MPX5700 sensor measures pressure in **kPa**.
2. The system converts kPa to PSI:

```
PSI = kPa × 0.145038
```

3. A calibration multiplier is applied:

```
LBS = PSI × multiplier
```

4. The final pressure value is displayed on the LCD.
5. Users can manually increase or decrease displayed pressure using push buttons.

---

## 🔌 I2C Configuration

| Device         | I2C Address |
| -------------- | ----------- |
| MPX5700 Sensor | 0x16 – 0x19 |
| LCD Display    | 0x2C        |

Ensure the I2C address in the code matches your hardware configuration.

---

## 📂 Repository Contents

* `Test_1_MPX5700` → Sensor testing code
* `Test_2_LCD` → LCD testing code
* `Test_3_Final_System` → Complete integrated pressure display system
* `Pressure_tests.docx` → Detailed documentation
* `Connection_Diagram` → Wiring diagram image

---

## 🚀 Getting Started

### 1️⃣ Install Required Libraries

Install from Arduino Library Manager:

* `DFRobot_MPX5700`
* `DFRobot_LcdDisplay`

If not found, download from DFRobot’s official GitHub repository.

---

### 2️⃣ Upload Code

1. Connect Arduino via USB
2. Select correct board (Tools → Board)
3. Select correct port (Tools → Port)
4. Upload the desired test file

Open **Serial Monitor** (115200 baud) for debugging output.

---

## 🔧 Troubleshooting

| Issue              | Possible Cause          | Solution                      |
| ------------------ | ----------------------- | ----------------------------- |
| LCD blank          | Wrong wiring or address | Check SDA/SCL & 0x2C address  |
| Sensor error       | I2C conflict            | Verify wiring & address       |
| Fluctuating values | Low averaging           | Increase sample size          |
| Incorrect pressure | Multiplier mismatch     | Adjust calibration multiplier |

---

## 📊 Applications

* Industrial pressure monitoring
* Pneumatic systems
* Embedded measurement systems
* Educational embedded systems projects

---

## 👨‍💻 Author

**Muhammad Hassan**
Electronics Engineer
Embedded Systems 
