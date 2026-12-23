// SPDX-License-Identifier: GPL-3.0-or-later
//
// The SDK registers the GPIO interrupt service through the "ipc" task of the core,
// whose stack is 1 KB and fixed in the precompiled libraries. A tick interrupt at the
// wrong moment overflows it: "Stack canary watchpoint triggered (ipc1)" at boot.
// A task pinned to the target core can make the call on its own stack instead.
// Linked in with -Wl,--wrap=esp_ipc_call_blocking.

#include <esp_ipc.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

extern "C" esp_err_t __real_esp_ipc_call_blocking(uint32_t cpu_id, esp_ipc_func_t func, void* arg);

extern "C" esp_err_t __wrap_esp_ipc_call_blocking(uint32_t cpu_id, esp_ipc_func_t func, void* arg) {
  if (func && cpu_id < portNUM_PROCESSORS && !xPortInIsrContext() && xTaskGetSchedulerState() ==
          taskSCHEDULER_RUNNING && xTaskGetAffinity(nullptr) == (BaseType_t)cpu_id) {
    func(arg);
    return ESP_OK;
  }
  return __real_esp_ipc_call_blocking(cpu_id, func, arg);
}
