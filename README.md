# 🛠️ Embedded C Foundations: Hardware Logic & System Design
**A professional engineering portfolio demonstrating low-level firmware architecture, real-time control, and memory-safe C programming.**

## 🎯 Overview
This repository contains a collection of "Bare-Metal" style C simulations developed on a **Redmi 14C** mobile environment. These projects focus on the fundamental logic required for industrial automation, automotive systems, and IoT connectivity.

## 📂 Project Structure

### 01. Protocol Decoders & Networking
* **Command Decoder:** A serial parser for robotic control using ASCII command pipelines.
* **Packet Router:** Simulates a network-level router that buffers and executes incoming data streams.

### 02. Memory Management
* **Circular Buffer Driver:** Demonstrates efficient data queuing and wrap-around logic for high-speed burst data.

### 03. Control Systems (Automotive & Industrial)
* **Smart Dash Encoder:** Translates mechanical shaft rotation into binary data for vehicle dashboards.
* **Security Hub:** A multi-zone monitoring system using bitwise logic to manage sirens and lockdowns.
* **Traffic Light & Conveyor Belt:** Real-time state machines for industrial process automation.

### 04. Power & IoT
* **Battery Manager:** A state-machine-driven driver for monitoring low-power IoT device health.

## 🚀 Key Technical Achievements
* **Memory Safety:** Implemented `snprintf` and `strncpy` to prevent buffer overflows.
* **System Architecture:** Used "Subtrees" and modular folder structures for enterprise-level code management.
* **Bitwise Efficiency:** Optimized data packing and sensor-masking for 8-bit microcontrollers.
