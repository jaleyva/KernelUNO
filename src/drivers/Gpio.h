#pragma once

#include <Arduino.h>

namespace Gpio {
  void init();
  bool validPin(uint8_t pin);
  bool write(uint8_t pin, bool high);
  bool toggle(uint8_t pin);
  bool read(uint8_t pin, uint8_t& value);
  bool setOutput(uint8_t pin);
  bool pwm(uint8_t pin, uint8_t value);
}
