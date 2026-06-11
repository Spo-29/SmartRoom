#include <LiquidCrystal.h>
#include <Servo.h>

LiquidCrystal lcd(12, 11, 10, 6, 5, 4);
Servo Servo1;

int irPinOUTSIDE = 2;
int irPinINSIDE = 3;
int LED = 8;
int fan = 7;
int servoPin = 9;

int count = 0;
int fanSpeed = 0;
int t = 30; // Hardcoded temperature for simulation
int baseTemp = 28;
int basePercent = 50;
int bluetoothControl = 0;
boolean manualFanEnable = false;

unsigned long door_timer = 0;
boolean isDoorOpen = false;
char data = 0;

// FIX: New robust state machine for counting
int sequence = 0; 
unsigned long seq_timer = 0;

unsigned long lastLcdUpdate = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  pinMode(irPinOUTSIDE, INPUT_PULLUP);
  pinMode(irPinINSIDE, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  pinMode(fan, OUTPUT);
  
  Servo1.attach(servoPin);
  Servo1.write(0); // Start with door closed
}

void humanCount() {
  int inOUT = !digitalRead(irPinOUTSIDE);
  int inIN = !digitalRead(irPinINSIDE);

  // Anti-Deadlock: If someone triggers a sensor but walks away, reset after 5 seconds
  if (sequence != 0 && (millis() - seq_timer > 5000)) {
    sequence = 0;
  }

  if (sequence == 0) { // Idle state
    if (inOUT && !inIN) {
      sequence = 1; // Started entering
      seq_timer = millis();
    } else if (inIN && !inOUT) {
      sequence = 2; // Started exiting
      seq_timer = millis();
    }
  }
  else if (sequence == 1) { // Currently Entering
    if (inIN && !inOUT) {
      count++;
      sequence = 0; // Successfully completed entry
    }
  }
  else if (sequence == 2) { // Currently Exiting
    if (inOUT && !inIN) {
      if (count > 0) count--;
      sequence = 0; // Successfully completed exit
    }
  }
}

void doorLogic() {
  int inOUT = !digitalRead(irPinOUTSIDE);
  int inIN = !digitalRead(irPinINSIDE);

  // If ANY sensor detects a person
  if (inOUT || inIN) {
    door_timer = millis(); // Reset the 3-second timer
    
    if (!isDoorOpen) {
      Servo1.write(180); // Set to 180 for maximum visual movement in Proteus
      isDoorOpen = true;
    }
  } 
  else {
    // If NO sensors are active, wait 3 seconds then close
    if (isDoorOpen && (millis() - door_timer >= 3000)) {
      Servo1.write(0);
      isDoorOpen = false;
    }
  }
}

void LEDLogic() {
  if (bluetoothControl == 0) {
    digitalWrite(LED, (count > 0) ? HIGH : LOW);
  }
}

void fanSpeedLogic() {
  if ((bluetoothControl == 0 && count == 0) || (bluetoothControl == 1 && !manualFanEnable)) {
    fanSpeed = 0;
    analogWrite(fan, 0);
    return;
  }

  int speedPercent = basePercent + (t - baseTemp) * 10;
  speedPercent = constrain(speedPercent, 0, 100);
  fanSpeed = speedPercent;
  int pwmValue = map(speedPercent, 0, 100, 0, 255);
  analogWrite(fan, pwmValue);
}

void bluetoothLogic() {
  if (Serial.available() > 0) {
    data = Serial.read();

    if (data == 'g') bluetoothControl = 1;
    else if (data == 'h') bluetoothControl = 0;

    if (bluetoothControl) {
      if (data == 'a') digitalWrite(LED, HIGH);
      if (data == 'b') digitalWrite(LED, LOW);
      if (data == 'c') manualFanEnable = true;
      if (data == 'd') {
        manualFanEnable = false;
        analogWrite(fan, 0);
      }
    }
  }
}

void loop() {
  humanCount();
  doorLogic();
  LEDLogic();
  fanSpeedLogic();
  bluetoothLogic();

  // Non-blocking LCD update
  if (millis() - lastLcdUpdate >= 300) {
    lastLcdUpdate = millis();

    lcd.setCursor(0, 0);
    lcd.print("H:");
    lcd.print(count);
    lcd.print("  "); 

    lcd.setCursor(5, 0);
    lcd.print("F:");
    lcd.print(fanSpeed);
    lcd.print("%  ");

    lcd.setCursor(0, 1);
    lcd.print("T:");
    lcd.print(t);
    lcd.print("C  ");

    lcd.setCursor(8, 1);
    lcd.print(bluetoothControl ? "MAN " : "AUTO");
  }

  // FIX: Crucial for Proteus. Gives the engine time to calculate motor physics.
  delay(20); 
}