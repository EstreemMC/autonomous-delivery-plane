#include <Arduino.h>

char val;
#define PPM_PIN 3                 
#define NUM_CHANNELS 6
#define FRAME_LENGTH 20000       
#define PULSE_WIDTH 400          

int currentChannel[NUM_CHANNELS] = {1500, 1500, 1000, 1500, 1500, 1500};
int targetChannel[NUM_CHANNELS]  = {1500, 1500, 1000, 1500, 1500, 1500};

float transitionsSpeed = 0.06; 

void setup() {
  pinMode(PPM_PIN, OUTPUT);
  digitalWrite(PPM_PIN, HIGH);  
  Serial.begin(115200); 
  while(!Serial); 
}

void loop() {
  // --- 1. READ REAL-TIME SERIAL STREAM ---
  while (Serial.available() > 0) {
    val = tolower(Serial.read());

    if (val == ' ') {
      // ONLY reset control surfaces to neutral. Leave Throttle (index 2) completely alone!
      targetChannel[0] = 1500; 
      targetChannel[1] = 1500; 
      targetChannel[3] = 1500; 
    } 
    else {
      switch (val) {
        // Pitch (Elevator)
        case 'w': targetChannel[1] = 1850; break; 
        case 's': targetChannel[1] = 1150; break; 
        
        // Roll (Ailerons)
        case 'd': targetChannel[0] = 1850; break; 
        case 'a': targetChannel[0] = 1150; break; 
        
        // Yaw (Rudder)
        case 'm': targetChannel[3] = 1850; break; 
        case 'n': targetChannel[3] = 1150; break; 
        
        // Throttle - Increased increment value to overcome interpolation damping
        case 'e': if (targetChannel[2] < 2000) targetChannel[2] += 35; break; 
        case 'q': if (targetChannel[2] > 1000) targetChannel[2] -= 35; break; 
      }
    }
  }

  // --- 2. MOVEMENT SMOOTHING ---
  for (int i = 0; i < NUM_CHANNELS; i++) {
    int difference = targetChannel[i] - currentChannel[i];
    currentChannel[i] += difference * transitionsSpeed;
  }

  // --- 3. GENERATE PPM SIGNAL ---
  unsigned long elapsed_time = 0;
  for (int i = 0; i < NUM_CHANNELS; i++) {
    digitalWrite(PPM_PIN, LOW);
    delayMicroseconds(PULSE_WIDTH);
    digitalWrite(PPM_PIN, HIGH);
    delayMicroseconds(currentChannel[i] - PULSE_WIDTH);
    elapsed_time += currentChannel[i];
  }
  
  digitalWrite(PPM_PIN, LOW);
  delayMicroseconds(PULSE_WIDTH);
  digitalWrite(PPM_PIN, HIGH);
  delayMicroseconds(FRAME_LENGTH - elapsed_time - PULSE_WIDTH);  
}