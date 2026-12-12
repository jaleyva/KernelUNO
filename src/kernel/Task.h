#pragma once

#include <Arduino.h>

enum TaskState : uint8_t {
  TASK_UNUSED = 0,
  TASK_READY,
  TASK_RUNNING
};

typedef void (*TaskFunction)();

struct KernelTask {
  const char* name;
  TaskFunction function;
  uint32_t periodMs;
  uint32_t lastRun;
  uint32_t executions;
  uint8_t priority;
  TaskState state;
};
