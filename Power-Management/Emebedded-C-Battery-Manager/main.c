#include <stdio.h>

// --- Hardware Abstraction Layer (HAL) ---
#define ERROR_OVERHEAT    1
#define ERROR_DISCONNECT  2
#define ERROR_LOG_FAIL    4

// --- Machine Definitions ---
enum {
    STATE_IDLE,
    STATE_READ,
    STATE_LOG
};

// --- Hardware Struct Blueprint ---
struct BatteryCell {
    int id;
    int currentTemp;
    unsigned int errorFlags; // Bitmask for system errors
};

// --- Driver Function ---
// Accepts a pointer to modify the actual hardware struct (Pass-by-Reference)
void checkSensors(struct BatteryCell *ptr) {
    printf("--- [DRIVER] Reading Sensor Data ---\n");
    
    // Simulate a hardware reading (e.g., from an ADC register)
    ptr->currentTemp = 45; 
    
    if (ptr->currentTemp > 40) {
        // Use Bitwise OR to set the flag without disturbing others
        ptr->errorFlags |= ERROR_OVERHEAT; 
    }
}

int main() {
    // 1. System Initialization
    struct BatteryCell cell = {1, 25, 0}; // ID 1, 25C, No Errors
    int currentState = STATE_IDLE;
    int loops = 0;
    char command; 

    // 2. Main System Loop
    // Simulating an infinite embedded loop (runs 10 times for demo)
    while (loops < 10) { 
        
        printf("\nSystem Menu (I: Idle, R: Read, L: Log): ");
        scanf(" %c", &command); // Space before %c consumes buffer newlines
        
        // 3. State Machine Logic
        switch (command) {
            case 'I':
                printf("--- State: IDLE ---\n");
                printf("System waiting for timer interrupt...\n");
                currentState = STATE_IDLE;
                break;

            case 'R':
                // Transition to READ state
                currentState = STATE_READ;
                // Call Driver: Pass the address of the cell
                checkSensors(&cell);
                break;

            case 'L':
                // Transition to LOG state
                currentState = STATE_LOG;
                printf("--- State: LOG ---\n");
                printf(">> Logging Data: Temp %dC | Flags: %d\n", cell.currentTemp, cell.errorFlags);
                
                // Check specific bitwise flags
                if (cell.errorFlags & ERROR_OVERHEAT) {
                    printf(">> ALERT: Overheat Detected!\n");
                }
                break;
                
            default:
                printf("Invalid Command. System remains in current state.\n");
                break;
        }
        
        loops++;
    }

    printf("System Shutdown.\n");
    return 0;
}

