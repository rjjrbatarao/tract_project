#include "ECU.h"


//////////////////////////////////////////////////////
//
//  BASE CONSTRUCTOR
//
ECU::ECU() {
  _cb_main_func = nullptr;
  _cb_trg_func[0] = nullptr;
  _btn_count = 0;
}

//////////////////////////////////////////////////////
//
//  BASE DESTRUCTOR
//
ECU::~ECU() {
}


void ECU::init(int pulse_pin, int dir_pin) {
  _pulse_pin = pulse_pin;
  _dir_pin = dir_pin;
  pinMode(pulse_pin, OUTPUT);
  pinMode(dir_pin, OUTPUT);
}

void ECU::addMain(EcuCallback cbfunc) {
  _cb_main_func = cbfunc;
}

void ECU::runServoCC(int pulse_count, bool can_return, int delay) {  // dir can be cc or ccw
  _inc_pulse = 0;
  digitalWrite(_dir_pin, LOW);
  while (pulse_count > 0) {
    pulse_count--;
    _inc_pulse++;
    if (_cb_trg_func[0] != nullptr) {
      for (int i = 0; i < _btn_count; i++) {
        if (_cb_trg_func[i]() == true) {
          break;  // break incase some buttons return true
        }
      }
    }

    if (_cb_main_func != nullptr) {
      if (_cb_main_func() == true) {
        break;  // break incase the main function returns true
      }
    }

    digitalWrite(_pulse_pin, HIGH);
    delayMicroseconds(1);
    digitalWrite(_pulse_pin, LOW);
    delayMicroseconds(3);
  }
  /**
  * Return to position
  */
  if (can_return == true) {
    delay(delay);
    digitalWrite(_dir_pin, HIGH);
    while (_inc_pulse > 0) {
      _inc_pulse--;
      digitalWrite(_pulse_pin, HIGH);
      delayMicroseconds(1);
      digitalWrite(_pulse_pin, LOW);
      delayMicroseconds(3);
    }
  }
}

void ECU::runServoCCW(int pulse_count, bool can_return, int delay) {  // dir can be cc or ccw
  _inc_pulse = 0;
  digitalWrite(_dir_pin, HIGH);
  while (pulse_count > 0) {
    pulse_count--;
    _inc_pulse++;
    if (_cb_trg_func[0] != nullptr) {
      for (int i = 0; i < _btn_count; i++) {
        if (_cb_trg_func[i]() == true) {
          break;  // break incase some buttons return true
        }
      }
    }

    if (_cb_main_func != nullptr) {
      if (_cb_main_func() == true) {
        break;  // break incase the main function returns true
      }
    }

    digitalWrite(_pulse_pin, HIGH);
    delayMicroseconds(1);
    digitalWrite(_pulse_pin, LOW);
    delayMicroseconds(3);
  }
  /**
  * Return to position
  */  
  if (can_return == true) {
    delay(delay);
    digitalWrite(_dir_pin, LOW);
    while (_inc_pulse > 0) {
      _inc_pulse--;
      digitalWrite(_pulse_pin, HIGH);
      delayMicroseconds(1);
      digitalWrite(_pulse_pin, LOW);
      delayMicroseconds(3);
    }
  }  
}

void ECU::addTrigger(EcuCallback cbfunc) {
  _cb_trg_func[_btn_count] = cbfunc;
  _btn_count++;
}


void ECU::update() {
  if (_cb_main_func != nullptr) {
    _cb_main_func();
  }
  if (_cb_trg_func[0] != nullptr) {
    for (int i = 0; i < _btn_count; i++) {
      _cb_trg_func[i]();
    }
  }
}
