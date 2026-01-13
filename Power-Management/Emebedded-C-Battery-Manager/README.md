# Embedded Battery Management System (BMS) Driver

## 🔋 Project Overview
This project implements a **Bare-Metal Battery Management Driver** written in C. It simulates the control logic for an E-Bike battery system, handling sensor data acquisition, error detection, and state management without relying on an operating system.

The core goal was to demonstrate **low-level memory manipulation** and **deterministic state flow** typical of safety-critical embedded firmware.

## 🛠 Technical Key Features
* **Hardware Abstraction Layer (HAL):** Uses pre-processor macros (`#define`) to map human-readable error states to binary flags.
* **Bitwise Register Manipulation:** Implements `|` (OR) logic to set specific error bits (Overheat, Disconnect) within a status register without disturbing other flags.
* **Finite State Machine (FSM):** Uses `enum` and `switch/case` logic to manage system transitions (IDLE $\to$ READ $\to$ LOG) efficiently.
* **Pointer-Based Driver Model:** The core driver logic (`checkSensors`) accepts pointers to battery structs, simulating a Pass-by-Reference architecture used in professional drivers to minimize memory overhead.
* **Interactive CLI:** Includes a debug loop allowing manual state transitions via user input.

## ⚙️ Architecture
The system operates on a `BatteryCell` struct blueprint:
```c
struct BatteryCell {
    int id;
    int currentTemp;
    unsigned int errorFlags; // Bitmask for errors
};
