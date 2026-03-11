# ESP32 Hand Gesture Controlled Robot 🤖

## 📌 Project Overview

This project demonstrates a **hand gesture controlled robot** using an **ESP32 microcontroller** and an **MPU6050 accelerometer/gyroscope sensor**.

The MPU6050 sensor is mounted on a glove worn by the user. When the user moves their hand in different directions, the sensor detects the motion and sends the data to another ESP32 using **ESP-NOW wireless communication**.

The receiving ESP32 processes the gesture and controls the robot's motors through an **L298N motor driver**.

This allows the robot to move **forward, backward, left, and right** based on hand gestures.

---

## 🎯 Features

* Wireless gesture-based robot control
* Real-time communication using ESP-NOW
* MPU6050 motion sensing
* ESP32 to ESP32 communication
* Differential drive robot using DC motors
* Low latency response

---

## 🧠 Working Principle

1. The **MPU6050 sensor** reads acceleration and tilt values of the hand.
2. The **ESP32 (sender)** processes these values.
3. The ESP32 sends control commands via **ESP-NOW**.
4. The **ESP32 (receiver)** receives the command.
5. The receiver drives motors using the **L298N motor driver**.

Example gestures:

| Hand Gesture  | Robot Movement |
| ------------- | -------------- |
| Tilt Forward  | Move Forward   |
| Tilt Backward | Move Backward  |
| Tilt Left     | Turn Left      |
| Tilt Right    | Turn Right     |
| Flat Hand     | Stop           |

---

## 🧰 Components Used

### Transmitter (Glove)

* ESP32 Development Board
* MPU6050 Accelerometer + Gyroscope
* Glove
* Battery

### Receiver (Robot)

* ESP32 Development Board
* L298N Motor Driver
* 200 RPM DC Motors
* Robot chassis
* Wheels
* Battery pack

---

## 🔌 Circuit Connections

### MPU6050 → ESP32 (Sender)

| MPU6050 | ESP32  |
| ------- | ------ |
| VCC     | 3.3V   |
| GND     | GND    |
| SDA     | GPIO21 |
| SCL     | GPIO22 |

---

### L298N → ESP32 (Receiver)

| L298N | ESP32  |
| ----- | ------ |
| IN1   | GPIO26 |
| IN2   | GPIO27 |
| IN3   | GPIO14 |
| IN4   | GPIO12 |
| ENA   | PWM    |
| ENB   | PWM    |

---

## 📡 Communication

Communication between transmitter and receiver is done using **ESP-NOW protocol**, which provides:

* Low latency
* No WiFi router required
* Direct ESP32 to ESP32 communication


## 🚀 How to Run

### 1️⃣ Upload Sender Code

Upload the sender code to the ESP32 connected with the MPU6050 sensor.

### 2️⃣ Upload Receiver Code

Upload the receiver code to the ESP32 connected with the L298N motor driver.

### 3️⃣ Power the System

* Power the glove ESP32 with battery
* Power the robot with battery pack

### 4️⃣ Control the Robot

Move your hand to control the robot direction.

---

## 🔮 Future Improvements

* Add obstacle avoidance
* Add camera streaming
* Add Bluetooth mobile control
* Use PID control for smoother movement

---

## 👨‍💻 Author

**Soumya Ranjan Sahoo**

Electronics & Embedded Systems Enthusiast
Projects focused on robotics, IoT, and assistive technology.

---
