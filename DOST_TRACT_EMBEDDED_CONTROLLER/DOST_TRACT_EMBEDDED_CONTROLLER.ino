#include "ECU.h"
#include <Adafruit_ADS1X15.h>
#include "MINMAX.h"

#define PULSE_PIN 25
#define DIR_PIN 23
#define STOP_PIN 13
#define LOADCELL_PIN A0


ECU my_ecu;
Adafruit_ADS1115 ads;
MINMAX mm;

bool mainFunction(bool is_running) {
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'f' && my_ecu.is_running == true) {
      my_ecu.runServoCC(1000, true, 1000);
    } else if (c == 'r' && my_ecu.is_running == true) {
      my_ecu.runServoCC(1000, true, 1000);
    } else if (c == 's' && my_ecu.is_running == true) {
      return true;
    } else if (c == 'k' && my_ecu.is_running == true) {
      my_ecu.runServoCC(200000, false, 0);
    } else if (c == 'l' && my_ecu.is_running == true) {
      my_ecu.runServoCCW(200000, false, 0);
    }
  }
  return false;
}

bool piezoFunction() {
  int16_t results = ads.readADC_Differential_0_1();  
  float voltage = ads.computeVolts(results);
  mm.add(results);
  if (mm.count() % 10 == 0) {
    if (mm.minimum() < -150.0 || mm.maximum() > 150.0) {// subject for tuning
      Serial.println("piezo triggered");
      return true;
    }    
  }
  return false;
}

bool loadcellFunction() {
  double loadcell_raw = analogRead(LOADCELL_PIN);
  /**
    TODO: MAPPING TO KNOWN VALUE FOR CALIBRATION
  */
  if(digitalRead(999) == HIGH){
    Serial.println("loadcell triggered");
    return true;
  }
  return false;
}

bool stopButtonFunction() {
  if(digitalRead(STOP_PIN) == LOW){
    Serial.println("stop triggered");
    return true;
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  /***
  Arduino Mega I2C pins
  SDA - 20
  SCL - 21
  */
  if (!ads.begin()) {
    Serial.println("Failed to initialize ADS.");
    while (1)
      ;
  } else {
    Serial.println("ADS 1115 found");
  }
  /**
  */
  pinMode(DIR_PIN, OUTPUT);
  pinMode(PULSE_PIN, OUTPUT);
  pinMode(STOP_PIN, INPUT_PULLUP);
  /**
  */
  my_ecu.init(PULSE_PIN, DIR_PIN);
  my_ecu.addMain(mainFunction);
  my_ecu.addTrigger(piezoFunction);
  my_ecu.addTrigger(loadcellFunction);
  /**
  */
  ads.setGain(GAIN_SIXTEEN);
  ads.setDataRate(RATE_ADS1115_860SPS);
  ads.startADCReading(ADS1X15_REG_CONFIG_CQUE_NONE, true);
  mm.setAutoResetCount(10);
}

void loop() {
  my_ecu.update();
}