
#ifndef __ECU_H_
#define __ECU_H_

#include <Arduino.h>
#define BTN_COUNT 10

using EcuCallback = bool (*)();

class ECU {

public:
  ECU();
  ~ECU();
  void init(int pulse_pin, int dir_pin);
  void addMain(EcuCallback cbfunc);
  void addTrigger(EcuCallback cbfunc);
  void runServoCC(int pulse_count, bool can_return, int delay);
  void runServoCCW(int pulse_count, bool can_return, int delay);
  void update();

private:
  EcuCallback _cb_main_func;
  EcuCallback _cb_trg_func[BTN_COUNT];
  int _btn_count = 0;
  int _pulse_pin = 0;
  int _dir_pin = 0;
  uint32_t _inc_pulse = 0;
};

#endif