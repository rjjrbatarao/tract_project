#include "ECU.h"
#define PULSE_PIN 25
#define DIR_PIN 23
#define STOP_PIN 13
#define PIEZO_PIN A0


ECU my_ecu;

bool mainFunction() {
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'f') {
      my_ecu.runServoCC(1000, true);
    } else if (c == 'r') {
      my_ecu.runServoCC(1000, true);
    } else if (c == 's') {
      return true;
    } else if (c == 'k') {
      my_ecu.runServoCC(200000, false);
    } else if (c == 'l') {
      my_ecu.runServoCCW(200000, false);
    }
  }
  return false;
}

bool piezoFunction() {
  if(digitalRead()){
    return true;
  }
  return false;
}

bool loadcellFunction() {
  if(){
    return true;
  }
  return false;
}

bool stopButtonFunction() {
  if(){
    return true;
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(PULSE_PIN, OUTPUT);
  pinMode(STOP_PIN, INPUT_PULLUP);
  my_ecu.init(PULSE_PIN, DIR_PIN);
  my_ecu.addMain(mainFunction);
  my_ecu.addTrigger(piezoFunction);
  my_ecu.addTrigger(loadcellFunction);
}

void loop() {
  my_ecu.update();
}