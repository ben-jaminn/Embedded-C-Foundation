#include <stdio.h>

// This is our 'Serial Out' Buffer (The parking space in RAM)
char uart_tx_buffer[100]; 

void simulate_uart_send(float temp, int hum) {
    printf("\n[UART] Preparing Data for Transmission...\n");

    /* snprintf is the 'Senior Engineer' version of sprintf.
       It prevents 'Buffer Overflow' by limiting the characters to 100.
    */
    snprintf(uart_tx_buffer, sizeof(uart_tx_buffer), 
             "{\"temp\": %.2f, \"hum\": %d, \"dev\": \"System\", \"status\": \"OK\"}", 
             temp, hum);

    printf("[UART] Outgoing Stream: %s\n", uart_tx_buffer);
    printf("[UART] Packet Size   : %lu bytes\n", (unsigned long)sizeof(uart_tx_buffer));
}

int main() {
    float current_temp = 28.45;
    int current_hum = 65;

    // Simulate the first 'Transmission'
    simulate_uart_send(current_temp, current_hum);

    // Simulate a change in weather
    current_temp = 31.20;
    current_hum = 82;
    simulate_uart_send(current_temp, current_hum);

    return 0;
}
