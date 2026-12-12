#include "Shell.h"
#include "../config/KernelConfig.h"
#include "../kernel/Scheduler.h"
#include "../drivers/Gpio.h"
#include "../memory/Memory.h"
#include "../system/Logger.h"
#include "../system/SystemInfo.h"
#include <string.h>
#include <stdlib.h>

namespace {
  char input[KERNELUNO_SHELL_LEN];
  uint8_t inputLength = 0;
  bool overflow = false;

  void prompt() {
    Serial.print(F("root@kerneluno:/$ "));
  }

  void printHelp() {
    Serial.println(F("Commands:"));
    Serial.println(F("  help                 Show commands"));
    Serial.println(F("  uname                Kernel and hardware"));
    Serial.println(F("  uptime               System uptime"));
    Serial.println(F("  free                 Estimated free SRAM"));
    Serial.println(F("  tasks                Scheduler task table"));
    Serial.println(F("  gpio <2-13> on|off|toggle"));
    Serial.println(F("  read <2-13>          Read pin (INPUT_PULLUP)"));
    Serial.println(F("  pwm <3|5|6|9|10|11> <0-255>"));
    Serial.println(F("  dmesg                Kernel event log"));
    Serial.println(F("  clear                Clear terminal"));
    Serial.println(F("  reboot               Restart MCU"));
    Serial.println(F("Note: D0/D1 reserved for UART; D13 is heartbeat LED."));
  }

  bool parseUnsigned(const char* text, long& value) {
    if (text == nullptr || *text == '\0') return false;
    char* end = nullptr;
    value = strtol(text, &end, 10);
    return (*end == '\0' && end != text);
  }

  void execute(char* line) {
    char* command = strtok(line, " \t");
    char* arg1 = strtok(nullptr, " \t");
    char* arg2 = strtok(nullptr, " \t");
    char* extra = strtok(nullptr, " \t");

    if (command == nullptr) return;
    if (extra != nullptr) {
      Serial.println(F("Error: too many arguments."));
      return;
    }

    if (strcmp(command, "help") == 0) {
      printHelp();
    } else if (strcmp(command, "uname") == 0) {
      SystemInfo::printUname();
    } else if (strcmp(command, "uptime") == 0) {
      SystemInfo::printUptime();
    } else if (strcmp(command, "free") == 0) {
      Memory::printStatus();
    } else if (strcmp(command, "tasks") == 0) {
      Scheduler::printTasks();
    } else if (strcmp(command, "dmesg") == 0) {
      Logger::printLog();
    } else if (strcmp(command, "clear") == 0) {
      for (uint8_t i = 0; i < 25; ++i) Serial.println();
    } else if (strcmp(command, "gpio") == 0) {
      long pinValue;
      if (!parseUnsigned(arg1, pinValue) || pinValue > 255 || arg2 == nullptr) {
        Serial.println(F("Usage: gpio <2-13> on|off|toggle"));
        return;
      }
      const uint8_t pin = (uint8_t)pinValue;
      if (!Gpio::validPin(pin)) {
        Serial.println(F("Error: invalid pin (D0/D1 reserved for UART)."));
        return;
      }
      if (strcmp(arg2, "on") == 0) {
        Gpio::write(pin, true);
      } else if (strcmp(arg2, "off") == 0) {
        Gpio::write(pin, false);
      } else if (strcmp(arg2, "toggle") == 0) {
        Gpio::toggle(pin);
      } else {
        Serial.println(F("Expected on, off or toggle."));
        return;
      }
      Serial.println(F("GPIO operation OK."));
      Logger::log("GPIO command executed");
    } else if (strcmp(command, "read") == 0) {
      long pinValue;
      uint8_t value;
      if (!parseUnsigned(arg1, pinValue) || pinValue > 255 ||
          !Gpio::read((uint8_t)pinValue, value)) {
        Serial.println(F("Usage: read <valid pin>"));
        return;
      }
      Serial.print(F("D"));
      Serial.print(pinValue);
      Serial.print(F(" = "));
      Serial.println(value == HIGH ? F("HIGH") : F("LOW"));
    } else if (strcmp(command, "pwm") == 0) {
      long pinValue, pwmValue;
      if (!parseUnsigned(arg1, pinValue) || !parseUnsigned(arg2, pwmValue) ||
          pinValue > 255 || pwmValue > 255 ||
          !Gpio::pwm((uint8_t)pinValue, (uint8_t)pwmValue)) {
        Serial.println(F("Usage: pwm <3|5|6|9|10|11> <0-255>"));
        return;
      }
      Serial.println(F("PWM operation OK."));
      Logger::log("PWM command executed");
    } else if (strcmp(command, "reboot") == 0) {
      Serial.println(F("Restarting..."));
      Logger::log(F("Reboot requested"));
      Serial.flush();
      SystemInfo::reboot();
    } else {
      Serial.println(F("Unknown command. Type 'help'."));
    }
  }
}

namespace Shell {

void init() {
  inputLength = 0;
  overflow = false;
  input[0] = '\0';
}

void poll() {
  // Limit bytes consumed per scheduler pass so Shell cannot monopolize the CPU.
  uint8_t budget = 8;
  while (Serial.available() > 0 && budget-- > 0) {
    const char c = (char)Serial.read();

    if (c == '\r' || c == '\n') {
      if (inputLength > 0 || overflow) {
        Serial.println();
        if (overflow) {
          Serial.println(F("Error: command too long."));
        } else {
          input[inputLength] = '\0';
          execute(input);
        }
        inputLength = 0;
        overflow = false;
        input[0] = '\0';
        prompt();
      }
    } else if (c == 8 || c == 127) {
      if (inputLength > 0 && !overflow) {
        --inputLength;
        input[inputLength] = '\0';
        Serial.print(F("\b \b"));
      }
    } else if (c >= 32 && c <= 126) {
      if (inputLength < KERNELUNO_SHELL_LEN - 1 && !overflow) {
        input[inputLength++] = c;
        Serial.print(c);
      } else {
        overflow = true;
      }
    }
  }
}

} // namespace Shell
