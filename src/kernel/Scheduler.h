#pragma once

#include <Arduino.h>
#include "Task.h"

namespace Scheduler {
  void init();
  bool addTask(const char* name, TaskFunction function,
               uint32_t periodMs, uint8_t priority);
  void run();
  void printTasks();
  uint8_t taskCount();
}
