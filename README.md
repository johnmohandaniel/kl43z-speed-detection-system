# 🚗 KL43Z Speed Detection & Monitoring System

## 📌 Overview
This project implements a real-time vehicle speed monitoring system using the NXP KL43Z microcontroller. The system measures the speed of a moving object using two IR sensors and compares it against a dynamically adjustable speed limit set via a potentiometer.

The system also logs speed data and integrates with a Bash script to process violations and calculate fines automatically.

---

## ⚙️ Features
- Real-time speed detection using dual IR sensors
- Interrupt-based event handling for precise timing
- Speed calculation using hardware timers (100 ms intervals)
- Dynamic speed limit using ADC + potentiometer
- LED alert system for speeding violations
- Serial logging using `printf` (ID:Speed:SpeedLimit)
- Automated fine calculation using Bash script
- Persistent database storage of violations

---

## 🧠 System Architecture

### Embedded System (KL43Z)
- IR Sensor 1 (Start) → starts timer
- IR Sensor 2 (Stop) → stops timer
- Speed is calculated based on elapsed time between sensors
- Potentiometer sets speed limit using ADC
- Red LED turns ON if speed exceeds limit
- Each vehicle is assigned a unique ID

### Data Flow
Vehicle → IR Sensors → Timer → Speed Calculation → Serial Output → Log File → Bash Script → Database

---

## 🔌 Hardware Components
- NXP KL43Z Microcontroller
- 2 × IR Sensor Modules
- Potentiometer (with voltage divider)
- LEDs (Green + Red)
- Breadboard & wiring

---

## ⚡ How It Works

### Speed Calculation
Speed is computed using:

Speed = Distance / Time

Where:
- Distance = 10 meters (fixed between sensors)
- Time = measured using timer interrupts

The system combines:
- 100 ms timer intervals
- Current timer value

to achieve high accuracy.

---

### Speed Limit Mapping
The potentiometer value is converted using ADC (12-bit resolution) and mapped to a speed range of:

20 km/h → 100 km/h

---

### Event Flow
1. Vehicle passes Sensor 1 → timer starts  
2. Vehicle passes Sensor 2 → timer stops  
3. Speed is calculated  
4. Compared with speed limit  
5. If exceeded → Red LED turns ON  
6. Data sent via serial:

ID:Speed:SpeedLimit

---

## 🖥️ Logging System
- Data is transmitted using `printf`
- Logged using PuTTY into:

SpeedLog.log

Example:
1:30:100  
2:110:100  
3:125:100  

---

## 🐧 Bash Integration

A Bash script processes logged data every 10 seconds.

### Tasks:
- Reads new entries from SpeedLog.log  
- Compares with existing database  
- Calculates fines  
- Updates Database.txt  

### Fine Calculation Logic:

| Speed Difference (Δv) | Fine |
|----------------------|------|
| < 10 km/h            | $0   |
| 10–19 km/h           | $50  |
| 20–29 km/h           | $100 |
| ≥ 30 km/h            | $100 + 10 × (Δv − 30) |

---

## 📂 File Structure

kl43z-speed-detection-system/
├── src/
│   └── main.c
├── scripts/
│   └── Lab8.sh
├── README.md

---

## 📊 Example Output

### Speed Log:
1:30:100  
2:50:100  
3:110:100  

### Database:
1:30:100:0  
2:50:100:0  
3:110:100:50  

---

## 🚀 Key Concepts Demonstrated
- Embedded C programming  
- External interrupts (GPIO)  
- ADC configuration  
- Timer-based measurement (SysTick)  
- Real-time systems  
- Hardware-software integration  
- Bash scripting & file processing  

---

## 🔧 Future Improvements
- Add LCD display for speed output  
- Store data remotely (cloud/database)  
- Wireless communication (Bluetooth/WiFi)  
- Improve accuracy using calibration  

---

## 👨‍💻 Author
John Mohan Daniel  
Electrical Engineering Student — York University
