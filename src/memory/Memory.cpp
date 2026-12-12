#include "Memory.h"

#if defined(__AVR__)
extern char __heap_start;
extern void* __brkval;
#endif

namespace Memory {

int freeRam() {
#if defined(__AVR__)
  char stackVariable;
  const uintptr_t stackAddress = (uintptr_t)&stackVariable;
  const uintptr_t heapAddress =
      (__brkval == nullptr) ? (uintptr_t)&__heap_start : (uintptr_t)__brkval;
  return (stackAddress > heapAddress) ? (int)(stackAddress - heapAddress) : 0;
#else
  return -1; // Not available on non-AVR targets.
#endif
}

void printStatus() {
  Serial.print(F("Free SRAM (estimated): "));
  const int available = freeRam();
  if (available < 0) {
    Serial.println(F("not available on this architecture"));
  } else {
    Serial.print(available);
    Serial.println(F(" bytes"));
  }
}

} // namespace Memory
