#include "Gpio.h"
#include "../config/KernelConfig.h"

namespace Gpio {

void init() {
  pinMode(KERNELUNO_HEARTBEAT_PIN, OUTPUT);
  digitalWrite(KERNELUNO_HEARTBEAT_PIN, LOW);
}

bool validPin(uint8_t pin) {
  // D0/D1 are intentionally excluded because UART uses them.
  return pin >= KERNELUNO_GPIO_MIN && pin <= KERNELUNO_GPIO_MAX;
}

bool setOutput(uint8_t pin) {
  if (!validPin(pin)) return false;
  pinMode(pin, OUTPUT);
  return true;
}

bool write(uint8_t pin, bool high) {
  if (!validPin(pin)) return false;
  pinMode(pin, OUTPUT);
  digitalWrite(pin, high ? HIGH : LOW);
  return true;
}

bool toggle(uint8_t pin) {
  if (!validPin(pin)) return false;
  pinMode(pin, OUTPUT);
  digitalWrite(pin, digitalRead(pin) == HIGH ? LOW : HIGH);
  return true;
}

bool read(uint8_t pin, uint8_t& value) {
  if (!validPin(pin)) return false;
  pinMode(pin, INPUT_PULLUP);
  value = (uint8_t)digitalRead(pin);
  return true;
}

bool pwm(uint8_t pin, uint8_t value) {
  if (!validPin(pin)) return false;

  // Arduino UNO PWM-capable pins: 3, 5, 6, 9, 10, 11.
  const bool pwmPin = (pin == 3 || pin == 5 || pin == 6 ||
                       pin == 9 || pin == 10 || pin == 11);
  if (!pwmPin) return false;

  pinMode(pin, OUTPUT);
  analogWrite(pin, value);
  return true;
}

} // namespace Gpio
