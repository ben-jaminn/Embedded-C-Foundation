#include <stdio.h>

// --- REGISTER DEFINITIONS ---
unsigned char virtual_pins = 0b00000000; // Represents physical wires

// --- PACKET DEFINITIONS ---
#define MASK_TYPE   0x80
#define MASK_ZONE   0x70
#define MASK_ACTION 0x0E
#define MASK_VALUE  0x01

// --- PIN MASKS ---
#define PIN_POWER    (1 << 0)
#define PIN_SIREN    (1 << 1)
#define PIN_LOCKDOWN (1 << 2)

void hardware_driver(int action, int value) {
    printf("\n[DRIVER] Executing Hardware Change...");
    
    if (action == 1) { // Action 1 = ARM/LOCKDOWN
        if (value == 1) {
            // TASK: Turn ON the Lockdown Pin using bitwise OR
            virtual_pins |= PIN_LOCKDOWN;
            printf("\n >>> PHYSICAL: LOCKDOWN SOLENOID ENGAGED.");
        } else {
            // TASK: Turn OFF the Lockdown Pin using AND + NOT
            virtual_pins &= ~PIN_LOCKDOWN;
            printf("\n >>> PHYSICAL: LOCKDOWN SOLENOID RELEASED.");
        }
    } 
    else if (action == 2) { // Action 2 = DISARM
    //TASK: Turn of Siren Pin and Lockdiwn Pin
    virtual_pins &= ~(PIN_LOCKDOWN | PIN_SIREN);
    printf("\n >>> PHYSICAL: SIREN AND LOCKDOWN DISARMED");
    }
    else if (action == 3) { // Action 3 = ALERT/SIREN
        // TASK: Toggle the Siren Pin using XOR
        virtual_pins ^= PIN_SIREN;
        printf("\n >>> PHYSICAL: SIREN STATE TOGGLED.");
    }
}

void process_packet(unsigned char packet) {
    int type   = (packet & MASK_TYPE) >> 7;
    int action = (packet & MASK_ACTION) >> 1;
    int value  = (packet & MASK_VALUE);

    if (type == 1) {
        hardware_driver(action, value);
    }
}

void show_pin_status() {
    printf("\n--- HARDWARE PIN VOLTAGE ---");
    printf("\n[PIN 0 - POWER]    : %s", (virtual_pins & PIN_POWER) ? "3.3V (ON)" : "0V (OFF)");
    printf("\n[PIN 1 - SIREN]    : %s", (virtual_pins & PIN_SIREN) ? "3.3V (ON)" : "0V (OFF)");
    printf("\n[PIN 2 - LOCKDOWN] : %s", (virtual_pins & PIN_LOCKDOWN) ? "3.3V (ON)" : "0V (OFF)");
    printf("\n----------------------------\n");
}

int main() {
    // Initial Power On
    virtual_pins |= PIN_POWER;
    show_pin_status();

    // 1. Receive packet 0xB3 (Control, Zone 3, ARM, Value 1)
    process_packet(0xB3);
    show_pin_status();

    // 2. Receive packet 0xB7 (Control, Zone 3, ALERT, Value 1)
    process_packet(0xB7);
    show_pin_status();
    
    // 3. Receive packet 0xD4 (Control, Zone 5, ALERT, Value 0)
    process_packet(0xD4);
    show_pin_status();

    return 0;
}
