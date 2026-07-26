# 🚗 Adaptive Headlight Control System

An embedded system designed to improve driving safety by dynamically adjusting the direction of vehicle headlights based on the steering angle. 

---

## 📘 Project Overview

Standard vehicle headlights illuminate straight ahead, which significantly reduces visibility around curves and corners. This project introduces an adaptive system that calculates the vehicle's steering angle and mechanically rotates the headlights to illuminate the road ahead. Additionally, the system features an automatic light detection module to turn the headlights on or off based on ambient lighting conditions.

---

## ⚙️ Hardware Components

* **Microcontroller:** AT89S51
* **Steering Sensor:** HC-SR04 Ultrasonic Sensor
* **Actuators:** 28BYJ-48 Stepper Motors (5V) with driver modules
* **Ambient Light Sensor:** Digital LDR Module
* **Headlight Simulators:** Laser Modules

---

## 📐 System Working & Mechanism

![Steering Rack Displacement](System_design.png)

* **Steering Detection:** The HC-SR04 ultrasonic sensor measures the displacement of an object attached to the vehicle's steering rack. As the steering wheel turns, the measured distance changes, which the microcontroller translates into a steering angle.
* **Headlight Rotation:** The calculated angle drives the stepper motors in a half-step sequence, smoothly rotating the headlights between -45° and +45° to match the curve of the road.
* **Automatic Lighting:** The digital LDR module continuously monitors ambient light. In dark conditions, the headlights activate and track the steering. In bright conditions, the headlights turn off and automatically reset to the default 0° forward-facing position.

---

## 💻 Software Implementation

The firmware is written in **Embedded C** and compiled using **Keil µVision**. The project is structured modularly:

* `main.c`: Initializes timers and handles the main loop checking the LDR sensor status.
* `ultrasonic.c`: Generates a 10µs trigger pulse and calculates the distance and required angle by timing the echo response.
* `stepper.c`: Drives the stepper motors using a half-step sequence (stride angle of 5.625°/64) for precise angular adjustments.

---

## 🚀 Future Scope

* **Dynamic Brightness Control:** Upgrading the digital LDR to an analog version and utilizing PWM to dynamically adjust headlight intensity.
* **Memory Integration:** Adding an EEPROM (like the AT24C02) to save the last known steering angle, ensuring the system resumes from the correct position after a power failure.
* **Algorithm Optimization:** Implementing Kalman or median filtering to smooth out ultrasonic sensor readings and improve response reliability.

---
