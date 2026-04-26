# IoT-Based Dumpster House Monitoring System

## Overview
This project is an IoT-based monitoring system designed to improve waste management in residential dumpster houses. It monitors air quality and waste level in real time using sensors connected to an ESP32 microcontroller. The system provides local and remote alerts when unsafe or critical conditions are detected.

---

## Objectives
- Monitor air quality and gas concentration using MQ135 sensor  
- Measure dumpster fill level using VL53L0X distance sensor  
- Provide real-time data transmission via IoT communication  
- Trigger alerts using buzzer, LED indicators, and Telegram notifications  
- Visualize data through Node-RED dashboard and ThingSpeak platform  

---

## Hardware Used
- ESP32 Microcontroller  
- MQ135 Gas Sensor  
- VL53L0X Distance Sensor  
- GPS Module  
- OLED Display  
- Buzzer (2 units)  
- Traffic Light LEDs (Red, Yellow, Green)  

---

## Hardware Configuration

| Component | ESP32 Pin | Voltage | Communication | Purpose | Placement | Notes |
|----------|----------|---------|---------------|---------|----------|------|
| MQ135 | D32 | 3.3V | Analog | Detect air quality | Dumpster house | Calibrated for NH₃, CO₂ detection |
| VL53L0X | SDA/SCL | 5V | I2C | Measure trash level | Dumpster roof | Mounted facing downward |
| GPS Module | RX/TX | 5V | UART | Provide location for alerts | Dumpster house | Outputs latitude & longitude |
| OLED Display | SDA/SCL | 3.3V | I2C | Display gas & trash data | Residence area | Local monitoring display |
| Buzzer 1 | D18 | 3.3V | Digital | Gas danger alert | Dumpster house | Active buzzer |
| Buzzer 2 | D19 | 3.3V | Digital | System alert indicator | Residence area | Secondary alert |
| Red LED | D25 | 3.3V | Digital | Dangerous gas level | Dumpster side | Blinks based on trash level |
| Yellow LED | D26 | 3.3V | Digital | Moderate gas level | Dumpster side | Warning indicator |
| Green LED | D27 | 3.3V | Digital | Safe gas level | Dumpster side | Normal condition indicator |

---

## System Features
- Real-time environmental monitoring  
- Cloud-based data transmission using MQTT  
- Dashboard visualization via Node-RED  
- Data logging and graphs using ThingSpeak  
- Telegram alert system with GPS location  

---

## How It Works
1. Sensors collect environmental data (gas level, waste level, GPS location).  
2. ESP32 processes and evaluates sensor readings.  
3. Data is sent to MQTT broker.  
4. Node-RED and ThingSpeak display real-time information.  
5. If thresholds are exceeded, alerts are triggered:
   - Buzzer and LED (local alert)  
   - Telegram message with location (remote alert)  

---

## Communication Flow
- ESP32 → MQTT Broker → Node-RED / ThingSpeak  
- ESP32 → Telegram Bot API (alerts)

---

## Software Used
- PlatformIO (VS Code)  
- Node-RED  
- ThingSpeak  
- Arduino Framework (ESP32)  

---

## Project Goal
To demonstrate how IoT technology can be applied to improve urban waste management by enabling real-time monitoring, automation, and early warning systems.

---

## Author
Final Year Project – IoT Dumpster Monitoring System
