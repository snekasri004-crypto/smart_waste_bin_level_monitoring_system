#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <IRremote.h>

#define PIR_PIN 16
#define TRIG_PIN 5
#define ECHO_PIN 18
#define SERVO_PIN 13
#define GREEN_LED 2
#define RED_LED 4
#define IR_RECEIVE_PIN 15

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo binLock;
bool isManualLock = false;
unsigned long lastIRTime = 0;
const unsigned long irDisplayDelay = 3000;

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  pinMode(PIR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  binLock.attach(SERVO_PIN);
  binLock.write(0);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  lcd.setCursor(0, 0);
  lcd.print("SmartWaste Bin");
}

void loop() {
  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.command == 162) {
      isManualLock = !isManualLock;
      lcd.clear();
      lcd.print(isManualLock ? "Manually Locked" : "Manually Unlocked");
      Serial.println(isManualLock ? "Manually Locked" : "Manually Unlocked");
      lastIRTime = millis();
    }
    IrReceiver.resume();
  }

  if (millis() - lastIRTime > irDisplayDelay) {
    if (digitalRead(PIR_PIN) == HIGH && !isManualLock) {
      lcd.clear();
      lcd.print("Motion Detected");
      binLock.write(90);

      digitalWrite(TRIG_PIN, LOW);
      delayMicroseconds(2);
      digitalWrite(TRIG_PIN, HIGH);
      delayMicroseconds(10);
      digitalWrite(TRIG_PIN, LOW);
      long duration = pulseIn(ECHO_PIN, HIGH);
      float distance = duration * 0.034 / 2;
      float binHeight = 20.0;
      float percentFull = ((binHeight - distance) / binHeight) * 100;
      if (percentFull < 0) percentFull = 0;
      if (percentFull > 100) percentFull = 100;

      lcd.setCursor(0, 1);
      lcd.print("Level: ");
      lcd.print((int)percentFull);
      lcd.print("%  ");

      if (!isManualLock) {
        if (percentFull >= 100) {
          digitalWrite(GREEN_LED, LOW);
          digitalWrite(RED_LED, HIGH);
          binLock.write(90);
          Serial.println("Bin Full! Locked.");
        } else {
          digitalWrite(GREEN_LED, HIGH);
          digitalWrite(RED_LED, LOW);
          binLock.write(0);
        }
      }
    }
  }
  delay(1000);
}