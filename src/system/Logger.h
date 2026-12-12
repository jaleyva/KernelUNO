#pragma once

#include <Arduino.h>

namespace Logger {
  void init();
  void log(const __FlashStringHelper* message);
  void log(const char* message);
  void printLog();
}
