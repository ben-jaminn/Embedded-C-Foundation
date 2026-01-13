#include <stdio.h>
#define TIME_RED 5000
#define TIME_GREEN 6000
#define TIME_YELLOW 2000

//Traffic light colours
enum {
	GREEN,
	YELLOW,
	RED
};

struct TrafficLight{
	int state;
	unsigned int timer; //To store the lastChangedTime
	volatile int cameraTriggered; //Simulated as an interrupt
};

//Simulates camera interrupt
void handleCamera(volatile struct TrafficLight *ptr){
	ptr->cameraTriggered = 1;
};

int main() {
	struct TrafficLight light = {GREEN, 0, 0};
	int loop = 0;
	int currentTime = 0;

   //Simulate infinite loop
	while(loop < 5000) {
		currentTime += 100;
		
		// SIMULATE A CAR (The Interrupt Trigger)
        // This pretends a car drives over the sensor every 15000ms
        if (currentTime % 15000 == 0) {
             printf("[SENSOR] Car Detected on Road...\n");
             handleCamera(&light); 
        }

        // CHECK THE FLAG (The Processor Logic)
        // Did the camera trigger? AND Is the light Red?
        if (light.cameraTriggered == 1) {
            
            if (light.state == RED) {
                printf(">>> SNAP! VIOLATION CAUGHT! <<<\n");
                printf(">>> Sending Ticket... <<<\n");
            } else {
                printf("[INFO] Car passed safely on Green/Yellow.\n");
            }
            
            // CRITICAL: Reset the flag so we don't take the same photo twice
            light.cameraTriggered = 0; 
        }
		
		//State Machine which depends on light.state
		switch(light.state){
			case GREEN:
			    if(currentTime - light.timer >= TIME_GREEN) //Simulate how long green is on
			     {
			    	light.state = YELLOW; //Automatically switches state to Yellow
			    	printf("Light is now Yellow\n");
			    	light.timer = currentTime;
			    }
			    break;
			    
			case YELLOW:
			    if(currentTime - light.timer >= TIME_YELLOW) //Simulates how long yellow is on
			     {
			    	light.state = RED; //Automatically switches state to Yellow
			    	printf("Light is now Red\n");
			    	light.timer = currentTime;
			    }
			    break;
			
			case RED:
			    if(currentTime - light.timer >= TIME_RED) //Simulates how long the red is on
			    {
			    	light.state = GREEN; //Automatically switches to green
			    	printf("Light is now Green\n");
			    	light.timer = currentTime;
			    }
			    break;
		}
		loop++;
	}
	return 0;
}
