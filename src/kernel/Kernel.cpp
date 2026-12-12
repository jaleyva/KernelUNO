#include "Kernel.h"
#include "Scheduler.h"
#include "../config/KernelConfig.h"
#include "../drivers/Gpio.h"
#include "../shell/Shell.h"
#include "../system/Logger.h"
#include "../system/SystemInfo.h"
#include "../memory/Memory.h"

namespace {
  uint32_t lastHeartbeat = 0;
  bool heartbeatState = false;
  uint32_t lastMonitorLog = 0;

  void shellTask() {
    Shell::poll();
  }

  void heartbeatTask() {
    const uint32_t now = millis();
    if ((uint32_t)(now - lastHeartbeat) >= 500UL) {
      lastHeartbeat = now;
      heartbeatState = !heartbeatState;
      digitalWrite(KERNELUNO_HEARTBEAT_PIN, heartbeatState ? HIGH : LOW);
    }
  }

  void monitorTask() {
    const uint32_t now = millis();
    if ((uint32_t)(now - lastMonitorLog) >= 30000UL) {
      lastMonitorLog = now;
      Logger::log("System monitor: alive");
    }
  }
}

namespace Kernel {

void init() {
  Serial.begin(115200);
  Gpio::init();
  Logger::init();
  Scheduler::init();

  Logger::log(F("KernelUNO boot"));
  Logger::log(F("GPIO driver initialized"));

  Shell::init();

  Scheduler::addTask("shell", shellTask, 1, 2);
  Scheduler::addTask("heartbeat", heartbeatTask, 10, 1);
  Scheduler::addTask("monitor", monitorTask, 100, 1);

  Serial.println();
  Serial.println(F("--------------------------------"));
  Serial.println(F("       KernelUNO 2.0 Alpha 1"));
  Serial.println(F("--------------------------------"));
  SystemInfo::printUname();
  Serial.println(F("Scheduler: cooperative"));
  Serial.println(F("Type 'help' for commands."));
  Logger::log(F("Scheduler initialized"));
  Serial.print(F("root@kerneluno:/$ "));
}

void run() {
  Scheduler::run();
}

} // namespace Kernel
