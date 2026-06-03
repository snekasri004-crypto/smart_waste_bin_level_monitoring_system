# smart_waste_bin_level_monitoring_system
# Smart Waste Bin Monitoring System

## Overview
An IoT-based smart waste bin system using ESP32 microcontroller
that automates bin lid control and monitors waste levels in real time.
Designed and simulated using Wokwi online simulator.

## Features
- Automatic lid control using PIR motion sensor
- Waste level monitoring using HC-SR04 ultrasonic sensor
- Manual override using IR remote control
- LCD display for real-time bin status
- Green LED - Bin has space
- Red LED - Bin is full

## Hardware Components
- ESP32 Microcontroller
- HC-SR04 Ultrasonic Sensor
- PIR Motion Sensor
- Servo Motor
- IR Receiver and Remote
- 16x2 LCD Display (I2C)
- Red and Green LEDs

## Libraries Required
- LiquidCrystal_I2C
- ESP32Servo
- IRremote
- Wire.h (built-in)

## Simulation
This project was designed and tested using Wokwi online simulator.
Link: https://wokwi.com

## Project Structure
smart-waste-bin-monitoring-system/
├── README.md
├── smart_waste_bin.ino
├── libraries.txt
├── bin_has_space.jpg
├── bin_full.jpg
├── motion_detected.jpg
├── manually_unlocked.jpg
├── manually_locked.jpg
└── manually_locked_full.jpg

## Output Screenshots
Bin Has Space
![Bin Has Space](bin_has_space.jpg)

Bin Full
![Bin Full](bin_full.jpg)

Motion Detected
![Motion Detected](motion_detected.jpg)

Manually Unlocked
![Manually Unlocked](manually_unlocked.jpg)

Manually Locked
![Manually Locked](manually_locked.jpg)

## Developer
Sneka M
B.E. Electronics and Communication Engineering
Anna University | 2026 Batch
GitHub: snekasri004-crypto
