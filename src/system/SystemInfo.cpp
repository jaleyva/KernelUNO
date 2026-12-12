#include "SystemInfo.h"
#include "../config/KernelConfig.h"
#include "../memory/Memory.h"

#if defined(__AVR__)
#include <avr/wdt.h>
#endif

namespace SystemInfo {

void printUname() {
  Serial.println(F("KernelUNO " KERNELUNO_VERSION));
  Serial.println(F("Kernel: cooperative AVR kernel"));
  Serial.println(F("CPU: ATmega328P @ 16 MHz (target: UNO R3)"));
  Memory::printStatus();
}

void printUptime() {
  const uint32_t seconds = millis() / 1000UL;
  Serial.print(F("Uptime: "));
  Serial.print(seconds / 3600UL);
  Serial.print(F("h "));
  Serial.print((seconds % 3600UL) / 60UL);
  Serial.print(F("m "));
  Serial.print(seconds % 60UL);
  Serial.println(F("s"));
}

void reboot() {
#if defined(__AVR__)
  wdt_enable(WDTO_15MS);
  while (true) { }
#else
  Serial.println(F("Watchdog reboot is only implemented for AVR."));
#endif
}

} // namespace SystemInfo
