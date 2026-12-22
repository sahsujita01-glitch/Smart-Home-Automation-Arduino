# Components Used – Smart Home Automation System

## 1. Main Controller
- Arduino UNO – Controls all sensors and output devices.

## 2. Sensors
- DHT11 – Measures temperature and humidity.
- PIR Motion Sensor – Detects human movement.
- Ultrasonic Sensor (HC-SR04) – Measures the distance of nearby objects.

## 3. Output Devices
- LED Light – Turns ON when motion is detected.
- Buzzer – Gives an alert when motion is detected and temperature exceeds 30°C.
- Micro Servo Motor – Controls the automatic door.
- RGB LCD Display – Displays temperature and distance information.

## 4. Supporting Components
- Breadboard – Used for circuit connections.
- Jumper Wires – Connect electronic components.
- USB Data Cable – Connects Arduino UNO to the computer.
- Motor Fan – Additional hardware component; not yet controlled by the current program.

## 5. Software Requirements
- Arduino IDE
- DHT Sensor Library (Adafruit DHT sensor library) and its documented sensor dependency support
- Grove RGB LCD Library (`rgb_lcd.h`)
- Servo Library
- Wire Library (included with Arduino)

Install the DHT and Grove libraries through `Sketch -> Include Library -> Manage Libraries...` if they are not already available. In Arduino IDE, select the Arduino UNO board and the correct serial port before uploading.

## 6. Pin Connections

| Component | Arduino Pin |
|---|---|
| PIR Sensor | D2 |
| Buzzer | D3 |
| DHT11 | D4 |
| LED | D6 |
| Ultrasonic Trigger | D7 |
| Ultrasonic Echo | D8 |
| Servo Motor | D9 |
| RGB LCD SDA | A4 |
| RGB LCD SCL | A5 |

## 7. Power and Grounding Notes
- Use a common ground between Arduino, sensors, LCD, buzzer, LED, and servo circuit.
- Do not power the servo continuously from the Arduino UNO 5 V pin without confirming the current limit.
- Use an external 5 V supply for the servo when needed, with shared GND and a voltage level appropriate for the servo.
- Do not connect the HC-SR04 Echo signal directly to an Uno that cannot tolerate a 5 V signal; use a resistor divider or compatible logic-level interface.
- The motor fan is currently not connected or controlled. It requires a transistor or motor driver and suitable power supply for future integration.
