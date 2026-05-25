# Smart Home Environmental Sensor Alert System

An IoT-based Smart Home Environmental Sensor Alert System using **Arduino UNO**, **ESP8266 NodeMCU**, **DHT11 Temperature & Humidity Sensor**, **MQ Gas Sensor**, **GSM Module**, and **ThingSpeak Cloud** for real-time environmental monitoring and alert notifications.

---

## 📌 Project Overview

This project continuously monitors:

* 🌡️ Temperature
* 💧 Humidity
* 🛢️ Gas Leakage / Air Quality

The sensor data is displayed and uploaded to the **ThingSpeak Cloud Platform** for remote monitoring.
When abnormal gas levels or unsafe environmental conditions are detected, the system sends **SMS alert notifications** to the user through a GSM module.

This system is suitable for:

* Smart homes
* Kitchen gas leakage monitoring
* Industrial safety
* Environmental monitoring
* IoT-based safety applications

---

## 🚀 Features

* Real-time temperature monitoring
* Humidity monitoring
* Gas leakage detection
* Cloud data logging using ThingSpeak
* SMS alert notification system
* Wireless IoT monitoring using ESP8266
* LCD display for live sensor values
* Portable battery-powered setup

---

## 🛠️ Components Used

| Component                    | Quantity    |
| ---------------------------- | ----------- |
| Arduino UNO                  | 1           |
| ESP8266 NodeMCU              | 1           |
| DHT11 Sensor                 | 1           |
| MQ Gas Sensor                | 1           |
| GSM Module (SIM800L/SIM900A) | 1           |
| 16x2 LCD Display             | 1           |
| Battery                      | 1           |
| Jumper Wires                 | As required |
| Breadboard / PCB             | 1           |

---

## ⚙️ Working Principle

1. The **DHT11 sensor** measures temperature and humidity.
2. The **MQ gas sensor** detects harmful gases or smoke concentration.
3. Arduino UNO reads sensor data continuously.
4. ESP8266 uploads the collected data to **ThingSpeak** using Wi-Fi.
5. Sensor readings are displayed on the LCD display.
6. If gas concentration exceeds the threshold level:

   * The GSM module sends an emergency SMS alert.
   * Warning notifications are triggered.

---

## 📡 ThingSpeak Monitoring

The system uploads live sensor values to ThingSpeak fields:

| Field   | Data        |
| ------- | ----------- |
| Field 1 | Temperature |
| Field 2 | Humidity    |
| Field 3 | Gas Value   |

---

## 📱 Alert Notification

When dangerous gas levels are detected, the system automatically sends alert messages such as:

```text
SMART HOME ENVIRONMENTAL SENSOR ALERT SYSTEM

Temperature: 32.9C
Humidity: 53.1%
Gas: 4.6 ppm
```

---

## 🔌 Circuit Connections

### DHT11 Sensor

| DHT11 | Arduino UNO |
| ----- | ----------- |
| VCC   | 5V          |
| GND   | GND         |
| DATA  | Digital Pin |

### MQ Gas Sensor

| MQ Sensor | Arduino UNO |
| --------- | ----------- |
| VCC       | 5V          |
| GND       | GND         |
| AO        | Analog Pin  |

### ESP8266

| ESP8266 | Arduino UNO |
| ------- | ----------- |
| TX      | RX          |
| RX      | TX          |
| GND     | GND         |

### GSM Module

| GSM Module | Arduino UNO |
| ---------- | ----------- |
| TX         | RX          |
| RX         | TX          |
| GND        | GND         |

---

## 📷 Project Output

### Hardware Setup

* Arduino UNO with ESP8266
* MQ Gas Sensor
* DHT11 Sensor
* GSM Alert System
* LCD Display Output

### Cloud Monitoring

* Real-time ThingSpeak graphical monitoring
* Temperature, humidity, and gas charts

### SMS Alert

* Automatic mobile notification during abnormal conditions

---

## 💻 Technologies Used

* Arduino IDE
* Embedded C
* IoT
* ThingSpeak Cloud
* GSM Communication
* ESP8266 Wi-Fi Module

---

## 📈 Applications

* Smart Home Automation
* Gas Leakage Detection
* Fire Safety Monitoring
* Industrial Environmental Monitoring
* Smart Kitchen Safety
* IoT Security Systems

---

## 🔮 Future Enhancements

* Mobile App Integration
* Buzzer Alarm System
* Firebase Cloud Integration
* AI-based Hazard Prediction
* Voice Alert System
* Smart Exhaust Fan Control

---

## 📚 Conclusion

The Smart Home Environmental Sensor Alert System provides a reliable and low-cost IoT solution for monitoring environmental conditions and detecting hazardous gas leakage in real time. By integrating cloud monitoring and GSM alert technology, the system enhances home and industrial safety efficiently.

---
