#include "ECU.h"
#define PULSE_PIN 25
#define DIR_PIN 23
#define PIEZO_PIN A0


ECU my_ecu;


void setup(){
  Serial.begin(115200);
  my_ecu.init(PULSE_PIN, DIR_PIN);
}

void loop(){
  my_ecu.update();
}