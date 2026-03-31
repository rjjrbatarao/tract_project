#include "ECU.h"
#include <Adafruit_ADS1X15.h>
#include "MINMAX.h"

#define PULSE_PIN 25
#define DIR_PIN 23
#define STOP_PIN 13
#define LOADCELL_PIN A0

#define DEBUG_ENABLE

ECU my_ecu;
Adafruit_ADS1115 ads;
MINMAX piezo;
MINMAX loadcell;

bool mainFunction() {
  bool state = false;
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'f' && my_ecu.is_running == false) {
#ifdef DEBUG_ENABLE
      Serial.println("forward");
#endif
      my_ecu.runServoCC(1000, true, 1000);
    } else if (c == 'r' && my_ecu.is_running == false) {
#ifdef DEBUG_ENABLE
      Serial.println("reverse");
#endif
      my_ecu.runServoCC(1000, true, 1000);
    } else if (c == 's' && my_ecu.is_running == true) {
#ifdef DEBUG_ENABLE
      Serial.println("software stop");
#endif
      my_ecu.is_running = false;
      state = true;
    } else if (c == 'k' && my_ecu.is_running == false) {
#ifdef DEBUG_ENABLE
      Serial.println("clockwise 90");
#endif
      my_ecu.runServoCC(200000, false, 0);
    } else if (c == 'l' && my_ecu.is_running == false) {
#ifdef DEBUG_ENABLE
      Serial.println("counter-clockwise 90");
#endif
      my_ecu.runServoCCW(200000, false, 0);
    }
  }
  return state;
}

bool piezoFunction() {
  bool state = false;
  if (my_ecu.is_running == true) {
    int16_t results = ads.readADC_Differential_0_1();
    float voltage = ads.computeVolts(results);
    piezo.add(results);
    if (piezo.count() % 10 == 0) {
      if (piezo.minimum() < -150.0 || piezo.maximum() > 150.0) {  // subject for tuning
#ifdef DEBUG_ENABLE
        Serial.println("piezo triggered");
#endif
        my_ecu.is_running = false;
        state = true;
      }
    }
  }
  return state;
}

bool loadcellFunction() {
  bool state = false;
  if (my_ecu.is_running == true) {
    double loadcell_raw = analogRead(LOADCELL_PIN);
    /**
    TODO: MAPPING TO KNOWN VALUE FOR CALIBRATION
  */
#ifdef DEBUG_ENABLE
    Serial.print("raw:");
    Serial.print(loadcell_raw);
    Serial.print(",min:");
    Serial.print(loadcell.minimum());
    Serial.print(",max:");
    Serial.println(loadcell.maximum());
#endif
    loadcell.add(loadcell_raw);
    if (loadcell.count() % 10 == 0) {
      if (loadcell.minimum() < -450.0 || loadcell.maximum() > 450.0) {  // subject for tuning
#ifdef DEBUG_ENABLE
        Serial.println("loadcell triggered");
#endif
        my_ecu.is_running = false;
        state = true;
      }
    }
  }
  return state;
}

bool stopButtonFunction() {
  bool state = false;
  if (my_ecu.is_running == true) {
    if (digitalRead(STOP_PIN) == LOW) {
#ifdef DEBUG_ENABLE
      Serial.println("emergency stop triggered");
#endif
      my_ecu.is_running = false;
      state = true;
    }
  }
  return state;
}

void setup() {
  Serial.begin(115200);
  /***
  Arduino Mega I2C pins
  SDA - 20
  SCL - 21
  */
  if (!ads.begin()) {
#ifdef DEBUG_ENABLE
    Serial.println("Failed to initialize ADS.");
#endif
    while (1)
      ;
  } else {
#ifdef DEBUG_ENABLE
    Serial.println("ADS 1115 found");
#endif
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
  my_ecu.addTrigger(stopButtonFunction);
  /**
  */
  ads.setGain(GAIN_SIXTEEN);
  ads.setDataRate(RATE_ADS1115_860SPS);
  ads.startADCReading(ADS1X15_REG_CONFIG_CQUE_NONE, true);
  piezo.setAutoResetCount(10);
  loadcell.setAutoResetCount(10);
}

void loop() {
  my_ecu.update();
}