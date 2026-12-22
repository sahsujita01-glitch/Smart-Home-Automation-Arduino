# Smart Home Automation System Using Arduino UNO

## Project Overview

The Smart Home Automation System is an Arduino-based project designed to make home activities easier, safer and more convenient through automation.

This project uses different sensors to detect human movement, monitor temperature and humidity, and control an automatic door. An LCD display is used to show real-time information.

## Objectives

- To detect human movement using a PIR sensor.
- To monitor temperature and humidity using DHT11.
- To control an LED automatically based on motion.
- To operate an automatic door using an ultrasonic sensor and servo motor.
- To activate a buzzer under specific temperature and motion conditions.
- To display sensor information on an RGB LCD.

## Components Used

1. Arduino UNO
2. DHT11 Temperature and Humidity Sensor
3. PIR Motion Sensor
4. Ultrasonic Sensor (HC-SR04)
5. Micro Servo Motor
6. RGB LCD Display
7. LED Light
8. Buzzer
9. Breadboard
10. Jumper Wires
11. USB Data Cable
12. Motor Fan (additional component, not controlled by the current code)

## Pin Connections

| Component | Arduino UNO Pin |
|---|---|
| PIR Sensor | D2 |
| Buzzer | D3 |
| DHT11 | D4 |
| LED | D6 |
| Ultrasonic Trig | D7 |
| Ultrasonic Echo | D8 |
| Servo Motor | D9 |
| RGB LCD SDA | A4 |
| RGB LCD SCL | A5 |

## Working Principle

**1. Motion Detection:** The PIR sensor detects human movement and sends a signal to Arduino.

**2. Automatic Lighting:** When motion is detected, the LED turns ON. Otherwise, it turns OFF.

**3. Temperature Monitoring:** The DHT11 sensor measures temperature and humidity.

**4. Automatic Door:** The ultrasonic sensor measures the distance of an object. When an object comes near, the servo motor opens the door. When the object moves away, the door closes.

**5. Buzzer Alert:** The buzzer activates when motion is detected and the temperature is above 30°C.

**6. LCD Display:** The RGB LCD displays temperature and distance readings.

## Software and Technologies

- Arduino IDE
- Embedded C/C++
- Arduino UNO
- DHT Sensor Library
- Grove RGB LCD Library
- Servo Library
- Wire Library

## Project Code

Two separate versions of the Arduino program are included in the `Code` folder:

- `smart_home_v1.ino` – Timed DHT11, LCD, and Serial updates with validated distance readings and hysteresis-based door control.
- `smart_home_v2.ino` – Improved version with the same features and more explicit door-filtering constants and status reporting.

Both versions use `millis()` for repeated scheduled operations. The ultrasonic measurement uses a bounded `pulseIn()` timeout and rejects measurements outside the valid 2–300 cm range.

## Project Images

### Circuit Connections
![Circuit Connections](Images/circuit_connection.jpeg)

### Final Prototype
![Final Prototype](Images/final_prototype.jpeg)

---

## 🎬 Project Demonstration

Watch the complete demonstration of our Smart Home Automation System using Arduino UNO.

[![Smart Home Automation System - Project Demonstration](https://img.youtube.com/vi/fgYVlEHljbw/maxresdefault.jpg)](https://youtu.be/fgYVlEHljbw)

▶️ [**Watch Full Project Demonstration on YouTube**](https://youtu.be/fgYVlEHljbw)

### Project Team

**Team Name:** Circuit_Breakers

**Institution:** KPR Institute of Engineering and Technology (KPRIET)

## Hardware Safety Notes

- Supply the servo from a stable 5 V source rated for its stall current. Do not rely on the Arduino UNO 5 V pin for a continuously loaded servo.
- Connect the servo supply GND and Arduino GND together.
- The HC-SR04 Echo output is 5 V logic. Use a resistor voltage divider or 5 V-to-3.3 V level-shifting circuit if the Arduino supply and sensor configuration require it; this UNO implementation should connect Echo to D8 only through a suitable divider if Echo exceeds 5 V logic tolerance expectations.
- The DHT11, PIR, ultrasonic sensor, LCD, and low-current LEDs/buzzer must share a common GND.
- The motor fan is not controlled by either Arduino program. A future fan must use a transistor or motor driver, flyback diode where applicable, and its own suitable supply rather than being connected directly to an Arduino pin.

## Future Improvements

- Add Wi-Fi connectivity for remote monitoring.
- Control home appliances using a mobile application.
- Add automatic fan control based on temperature using a transistor or motor driver.
- Integrate voice control.
- Improve security using additional sensors.

## Conclusion

This project demonstrates how Arduino and different electronic sensors can be used to develop a simple smart home automation system. It provides automatic lighting, temperature monitoring, motion detection and automatic door control.

**Project Category:** Internet of Things (IoT) / Embedded Systems

**Platform:** Arduino UNO