# Smart Room Automation System

**Authors:** Waliza Islam Sporshita (20230104029), Rabeya Bashri Mim (20230104033), Silvia Rahaman (20230104034)

**Course:** Microprocessors and Microcontrollers Lab (CSE 3118)
**Institution:** Ahsanullah University of Science and Technology, Dhaka, Bangladesh
**Submission Date:** 15/4/26

## Project Overview

This is a low-cost Smart Room Automation System built on an Arduino Uno. The system:
- Counts bidirectional human entry using two IR sensors.
- Reads temperature and humidity using a DHT11 sensor.
- Monitors ambient light using an LDR and controls an LED/light accordingly.
- Controls a 12V fan via PWM (MOSFET) to regulate cooling based on measured temperature.
- Operates a servo for an automated door with safe-close logic.
- Supports manual override via an HC-06 Bluetooth module.

## Features
- Real-time occupancy counting (entry/exit) with safe door control.
- Automatic light control based on LDR when room is occupied.
- Dynamic fan speed mapping: 50% at baseline temp, ±10% per °C from baseline.
- Manual mode via Bluetooth with simple character commands.
- 16x2 I2C LCD displays human count, temperature, humidity, and fan speed.

## Components (major)
- Arduino Uno R3
- DHT11 temperature & humidity sensor
- 2x IR obstacle sensors (for bidirectional entry/exit)
- 12V DC fan + IRFZ44N MOSFET (or similar) for PWM switching
- SG90 servo (door actuator)
- 16x2 LCD with I2C adapter
- LDR (light-dependent resistor)
- HC-06 Bluetooth module
- Breadboard, jumpers, suitable power supplies

## Pin Mapping (used in sketch)
- DHT11 data: digital pin `7`
- Fan PWM: digital pin `11` (connect MOSFET gate)
- Servo signal: digital pin `9`
- IR sensor (outside): digital pin `2`
- IR sensor (inside): digital pin `5`
- LDR: analog pin `A0`
- LED (room light simulate): digital pin `8`
- LCD: I2C (SDA/SCL to A4/A5 on Uno)
- Bluetooth HC-06: Arduino hardware Serial (RX/TX)

## Bluetooth Commands (serial)
- `g` → Manual Mode ON
- `h` → Auto Mode ON
- `a` → LED ON (when in manual mode)
- `b` → LED OFF (when in manual mode)
- `c` → Enable fan (manual)
- `d` → Disable fan (manual)

## Sketch
The Arduino sketch is in: [lcd/lcd.ino](lcd/lcd.ino)

## How to upload
1. Open the `lcd/lcd.ino` sketch in the Arduino IDE.
2. Select board: `Arduino Uno` and the correct serial port.
3. Install required libraries if missing: `DHT sensor library`, `LiquidCrystal_I2C`, `Servo`.
4. Compile and upload.

## Safety & Notes
- Keep high-current wiring (fan + MOSFET + 12V supply) separate from the Arduino 5V logic.
- Ensure common ground between Arduino and fan power supply.
- Calibrate IR sensors and DHT11 readings on your hardware; DHT11 has coarse resolution.

## License
MIT

---
*Created from the provided project sources.*