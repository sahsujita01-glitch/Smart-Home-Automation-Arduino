#include <DHT.h>
#include <Wire.h>
#include "rgb_lcd.h"
#include <Servo.h>

// Pin connections
const byte PIR_PIN = 2;
const byte BUZZER_PIN = 3;
const byte DHT_PIN = 4;
const byte LED_PIN = 6;
const byte ULTRASONIC_TRIG_PIN = 7;
const byte ULTRASONIC_ECHO_PIN = 8;
const byte SERVO_PIN = 9;

// Sensor and door settings
#define DHTTYPE DHT11
const float DOOR_OPEN_DISTANCE_CM = 10.0;
const float DOOR_CLOSE_DISTANCE_CM = 15.0;
const byte DOOR_OPEN_ANGLE = 90;
const byte DOOR_CLOSE_ANGLE = 0;

const unsigned long DHT_INTERVAL_MS = 2000;
const unsigned long ULTRASONIC_INTERVAL_MS = 80;
const unsigned long LCD_INTERVAL_MS = 500;
const unsigned long SERIAL_INTERVAL_MS = 1000;
const byte NEAR_COUNT_REQUIRED = 3;
const byte FAR_COUNT_REQUIRED = 5;

DHT dht(DHT_PIN, DHTTYPE);
rgb_lcd lcd;
Servo gateServo;

float temperature = NAN;
float humidity = NAN;
float distanceCm = -1.0;
bool doorOpen = false;
byte nearCount = 0;
byte farCount = 0;

unsigned long lastDhtRead = 0;
unsigned long lastUltrasonicRead = 0;
unsigned long lastLcdUpdate = 0;
unsigned long lastSerialUpdate = 0;

float readDistanceCm() {
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  const unsigned long durationUs = pulseIn(ULTRASONIC_ECHO_PIN, HIGH, 25000UL);
  if (durationUs == 0) {
    return -1.0;
  }

  const float measuredCm = durationUs * 0.0343 / 2.0;
  if (measuredCm < 2.0 || measuredCm > 300.0) {
    return -1.0;
  }

  return measuredCm;
}

void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  dht.begin();
  gateServo.attach(SERVO_PIN);
  gateServo.write(DOOR_CLOSE_ANGLE);

  lcd.begin(16, 2);
  lcd.setRGB(0, 100, 255);
  lcd.setCursor(0, 0);
  lcd.print("Smart Home");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(1000);
  lcd.clear();

  Serial.println("Smart Home System Started");
}

void loop() {
  const unsigned long now = millis();
  const bool motionDetected = digitalRead(PIR_PIN) == HIGH;

  if (now - lastUltrasonicRead >= ULTRASONIC_INTERVAL_MS) {
    lastUltrasonicRead = now;
    distanceCm = readDistanceCm();

    if (distanceCm > 0.0 && distanceCm <= DOOR_OPEN_DISTANCE_CM) {
      nearCount++;
      farCount = 0;
    } else if (distanceCm >= DOOR_CLOSE_DISTANCE_CM) {
      farCount++;
      nearCount = 0;
    } else if (distanceCm < 0.0) {
      nearCount = 0;
      farCount = 0;
    } else {
      nearCount = 0;
      farCount = 0;
    }

    if (!doorOpen && nearCount >= NEAR_COUNT_REQUIRED) {
      gateServo.write(DOOR_OPEN_ANGLE);
      doorOpen = true;
      Serial.println("DOOR OPEN");
      nearCount = 0;
    }

    if (doorOpen && farCount >= FAR_COUNT_REQUIRED) {
      gateServo.write(DOOR_CLOSE_ANGLE);
      doorOpen = false;
      Serial.println("DOOR CLOSED");
      farCount = 0;
    }
  }

  digitalWrite(LED_PIN, motionDetected ? HIGH : LOW);

  if (now - lastDhtRead >= DHT_INTERVAL_MS) {
    lastDhtRead = now;
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
  }

  const bool buzzerState = motionDetected &&
                           !isnan(temperature) &&
                           temperature > 30.0;
  digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);

  if (now - lastLcdUpdate >= LCD_INTERVAL_MS) {
    lastLcdUpdate = now;

    lcd.setCursor(0, 0);
    if (isnan(temperature) || isnan(humidity)) {
      lcd.print("DHT11 ERROR     ");
    } else {
      lcd.print("Temp: ");
      lcd.print(temperature, 1);
      lcd.print((char)223);
      lcd.print("C       ");
    }

    lcd.setCursor(0, 1);
    if (distanceCm > 0.0) {
      lcd.print("Dist:");
      lcd.print(distanceCm, 1);
      lcd.print("cm ");
      lcd.print(doorOpen ? "OPEN " : "CLOSE");
    } else {
      lcd.print("Dist: No Data   ");
    }
  }

  if (now - lastSerialUpdate >= SERIAL_INTERVAL_MS) {
    lastSerialUpdate = now;

    Serial.print("Temperature: ");
    if (isnan(temperature)) {
      Serial.print("ERROR");
    } else {
      Serial.print(temperature, 1);
      Serial.print(" C");
    }

    Serial.print(" | Humidity: ");
    if (isnan(humidity)) {
      Serial.print("ERROR");
    } else {
      Serial.print(humidity, 1);
      Serial.print(" %");
    }

    Serial.print(" | Motion: ");
    Serial.print(motionDetected ? "YES" : "NO");

    Serial.print(" | Distance: ");
    if (distanceCm > 0.0) {
      Serial.print(distanceCm, 1);
      Serial.print(" cm");
    } else {
      Serial.print("Out of range");
    }

    Serial.print(" | Buzzer: ");
    Serial.print(buzzerState ? "ON" : "OFF");

    Serial.print(" | Door: ");
    Serial.println(doorOpen ? "OPEN" : "CLOSED");
  }
}
