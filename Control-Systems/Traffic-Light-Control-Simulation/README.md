# Traffic Light Control System (Firmware Simulation)

## Project Overview
This project simulates the firmware for a smart traffic light controller. Unlike simple timer-based systems, this implementation handles **asynchronous events** (sensor triggers) alongside **state-based timing** logic.

It demonstrates how to manage critical timing (Red/Green/Yellow cycles) without blocking the CPU, allowing the system to detect traffic violations instantly.

## Technical Architecture
* **State Machine:** Cyclical logic handling transitions between GREEN (6s), YELLOW (2s), and RED (5s).
* **Interrupt Simulation:** Simulates a hardware interrupt (ISR) to detect vehicles crossing the stop line.
* **Non-Blocking Timers:** Uses a `millis()`-style delta timing approach (`currentTime - lastTime`) instead of blocking `delay()` functions.
* **Conditional Logic:** The camera trigger logic validates the current state (Red vs. Green) before issuing a violation ticket.

## Tech Stack
* **Language:** C (Embedded Logic)
* **Concepts:** Finite State Machines (FSM), Interrupt Flags (`volatile`), Pointer-based Structs.

## How to Run
1. Compile using any C compiler (GCC, Clang).
2. Run the executable.
3. Observe the console logs. The system will auto-cycle lights and randomly simulate car passages.
4. Watch for the `>>> SNAP! VIOLATION CAUGHT! <<<` message when a car overlaps with the Red state.
