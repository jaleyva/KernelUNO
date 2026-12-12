#include "Logger.h"
#include "../config/KernelConfig.h"
#include <string.h>
#include <avr/pgmspace.h>

namespace {
  struct LogEntry {
    uint32_t seconds;
    char message[KERNELUNO_LOG_LEN];
  };

  LogEntry entries[KERNELUNO_LOG_LINES];
  uint8_t nextEntry = 0;
  uint8_t entryCount = 0;

  void store(const char* message) {
    LogEntry& entry = entries[nextEntry];
    entry.seconds = millis() / 1000UL;
    strncpy(entry.message, message, KERNELUNO_LOG_LEN - 1);
    entry.message[KERNELUNO_LOG_LEN - 1] = '\0';

    nextEntry = (uint8_t)((nextEntry + 1) % KERNELUNO_LOG_LINES);
    if (entryCount < KERNELUNO_LOG_LINES) ++entryCount;
  }
}

namespace Logger {

void init() {
  nextEntry = 0;
  entryCount = 0;
  for (uint8_t i = 0; i < KERNELUNO_LOG_LINES; ++i) {
    entries[i].seconds = 0;
    entries[i].message[0] = '\0';
  }
}

void log(const __FlashStringHelper* message) {
  char buffer[KERNELUNO_LOG_LEN];
  strncpy_P(buffer, (PGM_P)message, KERNELUNO_LOG_LEN - 1);
  buffer[KERNELUNO_LOG_LEN - 1] = '\0';
  store(buffer);
}

void log(const char* message) {
  if (message == nullptr) return;
  store(message);
}

void printLog() {
  Serial.println(F("--- KernelUNO log ---"));
  const uint8_t oldest =
      (uint8_t)((nextEntry + KERNELUNO_LOG_LINES - entryCount) % KERNELUNO_LOG_LINES);

  for (uint8_t i = 0; i < entryCount; ++i) {
    const uint8_t index = (uint8_t)((oldest + i) % KERNELUNO_LOG_LINES);
    Serial.print('[');
    Serial.print(entries[index].seconds);
    Serial.print(F("s] "));
    Serial.println(entries[index].message);
  }
}

} // namespace Logger
