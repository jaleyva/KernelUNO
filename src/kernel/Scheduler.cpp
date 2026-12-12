#include "Scheduler.h"
#include "../config/KernelConfig.h"

namespace {
  KernelTask tasks[KERNELUNO_MAX_TASKS];
  uint8_t usedTasks = 0;
}

namespace Scheduler {

void init() {
  usedTasks = 0;
  for (uint8_t i = 0; i < KERNELUNO_MAX_TASKS; ++i) {
    tasks[i].name = nullptr;
    tasks[i].function = nullptr;
    tasks[i].periodMs = 0;
    tasks[i].lastRun = 0;
    tasks[i].executions = 0;
    tasks[i].priority = 0;
    tasks[i].state = TASK_UNUSED;
  }
}

bool addTask(const char* name, TaskFunction function,
             uint32_t periodMs, uint8_t priority) {
  if (name == nullptr || function == nullptr || usedTasks >= KERNELUNO_MAX_TASKS) {
    return false;
  }

  KernelTask& task = tasks[usedTasks++];
  task.name = name;
  task.function = function;
  task.periodMs = (periodMs == 0) ? 1 : periodMs;
  task.lastRun = millis() - task.periodMs; // First execution is immediately eligible.
  task.executions = 0;
  task.priority = priority;
  task.state = TASK_READY;
  return true;
}

void run() {
  const uint32_t now = millis();

  // Cooperative round-robin pass. Priority is reported for diagnostics in Alpha 1;
  // scheduling is deliberately non-preemptive and registration-ordered.
  for (uint8_t i = 0; i < usedTasks; ++i) {
    KernelTask& task = tasks[i];

    if (task.state == TASK_READY &&
        (uint32_t)(now - task.lastRun) >= task.periodMs) {
      task.state = TASK_RUNNING;
      task.lastRun = now;
      task.function();             // Must return quickly; no long delay() calls.
      ++task.executions;

      if (task.state == TASK_RUNNING) {
        task.state = TASK_READY;
      }
    }
  }
}

void printTasks() {
  Serial.println(F("ID  NAME       STATE    PERIOD  RUNS"));
  for (uint8_t i = 0; i < usedTasks; ++i) {
    Serial.print(i);
    Serial.print(F("   "));
    Serial.print(tasks[i].name);
    Serial.print(F("   "));
    Serial.print(tasks[i].state == TASK_RUNNING ? F("RUNNING") : F("READY"));
    Serial.print(F("   "));
    Serial.print(tasks[i].periodMs);
    Serial.print(F("ms   "));
    Serial.println(tasks[i].executions);
  }
}

uint8_t taskCount() {
  return usedTasks;
}

} // namespace Scheduler
