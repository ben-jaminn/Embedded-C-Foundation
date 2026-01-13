#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

// --- BIT DEFINITIONS ---
#define MASK_FUEL   0x0F  // Bits 0-3 (0000 1111)
#define MASK_TEMP   0x70  // Bits 4-6 (0111 0000)
#define MASK_LIGHT  0x80  // Bit 7 (1000 0000)

void simulate_uart_tx(unsigned char data) {
    printf("\n[UART TX] Starting Transmission...\n");
    printf(" START: 0\n");
    printf(" DATA : ");
    for(int i = 0; i < 8; i++) {
        int bit = (data >> i) & 1; // Extract 1 bit at a time
        printf("%d", bit);
    }
    printf("\n STOP : 1\n");
}

// Bit-shift logic and truncation
unsigned char pack_dash(int fuel, int temp, int light) {
    // Truncate inputs using AND so they don't bleed into other bits
    unsigned char f = (unsigned char)(fuel & 0x0F);
    unsigned char t = (unsigned char)(temp & 0x07);
    unsigned char l = (unsigned char)(light & 0x01);

    // Pack: Fuel(0-3) | Temp(4-6) | Light(7)
    unsigned char packet = f | (t << 4) | (l << 7);
    
    printf("\n--- ENCODER REPORT ---\n");
    printf("Packed Byte (Hex): 0x%02X\n", packet);
    return packet;
}

// Proper decoder for the "Receiver" side
void unpack_dash(unsigned char packet) {
    int fuel = packet & MASK_FUEL;
    int temp = (packet & MASK_TEMP) >> 4; // Slide back to read
    int light = (packet & MASK_LIGHT) >> 7;

    printf("\n--- DECODER REPORT ---\n");
    printf("Decoded Fuel: %d\n", fuel);
    printf("Decoded Temp: %d\n", temp);
    printf("Decoded Light: %s\n", (light == 1) ? "ON" : "OFF");
}

int main() {
    char input[10]; // Buffer for user input
    int f_in, t_in, l_in;

    printf("=== SMART DASH SYSTEM ===\n");
    
    while(1) {
        printf("\nInput fuel level (0-15): ");
        scanf("%s", input);
        f_in = atoi(input); // Convert string to integer

        printf("Input temperature (0-7): ");
        scanf("%s", input);
        t_in = atoi(input);

        printf("Input Engine light state (0/1): ");
        scanf("%s", input);
        l_in = atoi(input);

        // Validation
        if(f_in > 15 || t_in > 7 || l_in > 1) {
            printf("[!] WARNING: Values out of range. Truncation will occur.\n");
        }

        unsigned char p = pack_dash(f_in, t_in, l_in);
        simulate_uart_tx(p);
        unpack_dash(p);

        printf("\nContinue? (y/n): ");
        scanf("%s", input);
        if(input[0] == 'n') break;
    }
    return 0;
}
