# 🌡️ Water Temperature Monitoring & Control System

## 📌 Overview
This project implements an **automated water temperature monitoring and control system** using an Arduino-based embedded platform.  
The system continuously measures **water temperature**, **ambient air temperature**, and **water level**, displays the data on an LCD screen, logs measurements to an SD card, and **automatically controls a heating element** to maintain a user-defined target temperature.

The solution is designed to be **compact, energy-efficient, and scalable**, suitable for educational, domestic, and industrial applications.

---

## 🎯 Key Features
- 📏 **Water level monitoring** using an ultrasonic sensor (HC-SR04)
- 🌡️ **Water temperature measurement** (DS18B20 – waterproof)
- 🌬️ **Ambient air temperature monitoring** (DHT21)
- 🔄 **Automatic heating control** via relay
- 🎛️ **Target temperature adjustment** using rotary encoder
- 🖥️ **Real-time LCD display** (I2C 16x2)
- 💾 **Data logging to SD card** with timestamp (RTC DS1307)
- ⚠️ **Safety shutdown** when water level is critical
- ⏱️ **Non-blocking execution** using `millis()` timing

---

## 🧠 System Logic
- The user sets a **target water temperature** using a rotary encoder.
- If the measured water temperature falls below the target, the **relay activates the heater**.
- When the target temperature is reached, the heater is **automatically turned off**.
- The **ultrasonic sensor monitors water level** to prevent dry heating.
- Sensor data is:
  - displayed cyclically on the LCD
  - logged periodically to an SD card with timestamps

---

## 🧩 Hardware Components
- Arduino Nano / Arduino Uno (ATmega328p)
- DS18B20 Waterproof Temperature Sensor
- DHT21 Temperature Sensor
- HC-SR04 Ultrasonic Sensor
- Relay Module
- Water Heater (Resun RH-9000, 50W)
- Rotary Encoder + Push Button
- DS1307 Real-Time Clock (RTC)
- SD Card Module + microSD (16GB)
- LCD 1602 with I2C Interface
- 5V Power Supply (1000 mA)

---

## 🔌 Pin Configuration
| Component | Pin |
|--------|-----|
| DHT21 | D4 |
| DS18B20 | D6 |
| Relay | D5 |
| Rotary Encoder A | D3 |
| Rotary Encoder B | D2 |
| Button | D7 |
| Ultrasonic Trig | D10 |
| Ultrasonic Echo | D9 |
| SD Card CS | D8 |

---

## 📊 Display States
The LCD cycles automatically (or via button press) through:
1. Ambient air temperature
2. Water temperature
3. Water level status

Additional messages:
- `incalzire...` – heating active
- `Nivel critic!` – unsafe water level

---

## 💾 Data Logging
Sensor values are saved to the SD card every **15 minutes**:
- Timestamp (RTC)
- Air temperature
- Water temperature
- Target temperature

Data is stored in CSV format for easy analysis.

---

## 🛑 Safety Mechanisms
- Heater is **disabled immediately** if:
  - water level is outside safe limits
  - temperature sensor is disconnected
- Prevents dry heating and hardware damage

---

## ⚠️ Known Limitations
- Ambient air temperature is monitored but **not used in control logic**
- Arduino Nano introduces minor display latency due to limited resources
- No remote connectivity (offline system)

---

## 🚀 Possible Improvements
- ESP32 upgrade (Wi-Fi / Bluetooth)
- Web dashboard or mobile app
- Push notifications for critical events
- Multiple water temperature sensors
- Water stirring mechanism for uniform heating
- Additional sensors (pH, pressure, humidity)

---

## 🎓 Educational Value
This project is an excellent example of:
- Embedded systems design
- Sensor integration
- Real-time control systems
- Data logging and monitoring
- Energy-efficient automation

Suitable for students, hobbyists, and applied engineering demonstrations.

---

## 📜 License
This project is released for educational and non-commercial use.
