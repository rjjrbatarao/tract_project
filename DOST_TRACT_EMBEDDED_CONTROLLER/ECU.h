
#ifndef __ECU_H_
#define __ECU_H_

#include <Arduino.h>
#define BTN_COUNT 10



class ECU {

using EcuTrigCallback = bool (*)();
using EcuMainCallback = bool (*)();

public:
  ECU();
  ~ECU();
  void init(int pulse_pin, int dir_pin);
  void addMain(EcuMainCallback cbfunc);
  void addTrigger(EcuTrigCallback cbfunc);
  void runServoCC(int pulse_count, bool can_return, int timeout);
  void runServoCCW(int pulse_count, bool can_return, int timeout);
  void update();
  bool is_running = false;

private:
  EcuTrigCallback _cb_main_func;
  EcuTrigCallback _cb_trg_func[BTN_COUNT];
  int _btn_count = 0;
  int _pulse_pin = 0;
  int _dir_pin = 0;
  uint32_t _inc_pulse = 0;
  
};

#endif