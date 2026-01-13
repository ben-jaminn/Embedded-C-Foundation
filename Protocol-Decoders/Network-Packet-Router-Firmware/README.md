# Network Packet Router (Firmware Simulation)

## Project Overview
This project simulates a firmware-level packet router that receives, buffers, and executes commands from a simulated network stream. It implements a **Circular Buffer** to handle asynchronous data ingress and a **Packet Validator** to ensure data integrity before execution.

## Key Technical Features
* **Packet Structure:** Handles fixed-length packets (3 Bytes: Header, Command, Checksum).
* **Header Validation:** Validates incoming streams against a sync byte (`0xAA`) to prevent execution of corrupted data.
* **Error Handling:** Uses Bitwise Flags to report critical errors (`ERR_BUFFER_FULL`, `ERR_BAD_HEADER`) without halting the system.
* **Pointer Logic:** Efficiently manipulates read/write pointers (Head/Tail) to manage memory wrap-around.

## Tech Stack
* **Language:** C
* **Core Concepts:** Circular Buffers, Structs, Bitwise Operators, Pointer Arithmetic.

## How to Run
1. Compile with GCC/Clang.
2. Run the executable.
3. Input integer Command Codes.
4. Observe the System Status Register updating in real-time as packets are processed or rejected.
