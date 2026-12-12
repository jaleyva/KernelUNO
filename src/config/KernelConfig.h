#pragma once

#include <Arduino.h>

#define KERNELUNO_VERSION       "2.0 Alpha 1"
#define KERNELUNO_MAX_TASKS     4
#define KERNELUNO_LOG_LINES     8
#define KERNELUNO_LOG_LEN       32
#define KERNELUNO_SHELL_LEN     48

// D0/D1 are reserved for UART. D13 is used by the heartbeat task.
#define KERNELUNO_GPIO_MIN      2
#define KERNELUNO_GPIO_MAX      13
#define KERNELUNO_HEARTBEAT_PIN 13
