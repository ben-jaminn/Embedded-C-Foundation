#include <stdio.h>
#define BUFFER_SIZE 16
#define ERR_BUFFER_FULL 1
#define ERR_BAD_HEADER 2 //if the first byte isn't 0XAA
#define CMD_EXECUTED 4

struct CircularBuffer {
	char buffer[BUFFER_SIZE];
	unsigned int head;
	unsigned int tail;
};

struct system{
	unsigned int statusRegister;
	struct CircularBuffer rxBuffer; //The receive buffer 
};

void bufferWrite(struct CircularBuffer *cb, int data) {
    	// Write the 'data' into the buffer at the current 'head' index
    	cb->buffer[cb->head] = data;
    	// Move 'head' forward by 1
    	cb->head += 1;
    	// Wrap around using Modulo (%) for circular buffer
    	cb->head = cb->head % BUFFER_SIZE;
    	
    	printf("Data Captured: %d\n", data);
};

int bufferRead(struct CircularBuffer *cb, int *dataContainer) {
    // Check if Empty
    if (cb->head == cb->tail) {
        return 0; // Failure: Buffer is empty
    }

    // Grabs the data from the Tail
    *dataContainer = cb->buffer[cb->tail];
    // Move Tail forward
    cb->tail += 1;
    // Wrap around using Modulo (%) for circular buffer
    cb->tail = cb->tail % BUFFER_SIZE;
    
    return 1; // Success
}

void safetyLogic(struct system *sys, int *command) {
	// Calculate how many items are currently inside
	int items_in_buffer = (sys->rxBuffer.head - sys->rxBuffer.tail + BUFFER_SIZE) % BUFFER_SIZE;
	// Calculate space left
	int space_left = (BUFFER_SIZE - 1) - items_in_buffer;
	// Check if we have room for the FULL packet (3 bytes)
	if (space_left < 3) {
	   // FAIL!
	   printf("Error: Not enough space for packet!\n");
	   sys->statusRegister |= ERR_BUFFER_FULL;
	   } 
	   else {
	   	// SAFE! We know for a fact we have room for all 3.
	   	bufferWrite(&sys->rxBuffer, 0xAA);
	   	bufferWrite(&sys->rxBuffer, *command);
	   	bufferWrite(&sys->rxBuffer, 0x00);
	   	}
};

int main() {
	int code, header, command, checksum; 
	struct system cd = {0, {{0}, 0, 0}};
	
	while(1){
		printf("\nEnter command code 1 or 2: ");
		scanf("%d", &code);
		//Call Safety logic function
		safetyLogic(&cd, &code);
		
		int buffer_items = (cd.rxBuffer.head - cd.rxBuffer.tail + BUFFER_SIZE) % BUFFER_SIZE ;
		
		if(buffer_items >= 3){
			printf("Processing Command...\n");
			if(cd.rxBuffer.buffer[cd.rxBuffer.tail] != 0XAA){
				cd.statusRegister |= ERR_BAD_HEADER;
				printf("Corrupted packet!\n");
				cd.rxBuffer.tail = (cd.rxBuffer.tail + 3) % BUFFER_SIZE;

				printf("Data discarded\n");
			}
			else{
				bufferRead(&cd.rxBuffer, &header);
				bufferRead(&cd.rxBuffer, &command);
				bufferRead(&cd.rxBuffer, &checksum);
			}
			if(command == 1){
				printf("Turning on LED");
				cd.statusRegister |= CMD_EXECUTED;
			}
			else if(code == 2){
				printf("Sending Status");
				cd.statusRegister |= CMD_EXECUTED;
			}
			else{
				printf("Unknown command: %d", code);
			}
			printf("\nSystem status register: %d\n", cd.statusRegister);
		}
	}
			
	return 0;
}
