#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#define configCPU_CLOCK_HZ              12000000UL          // your clock, used to time the tick
#define configTICK_RATE_HZ              1000                // 1 tick = 1 ms
#define configTICK_TYPE_WIDTH_IN_BITS   TICK_TYPE_WIDTH_32_BITS
#define configUSE_PREEMPTION            1                   // higher priority tasks interrupt lower ones
#define configMAX_PRIORITIES            4
#define configMINIMAL_STACK_SIZE        128                 // in words (512 bytes)
#define configTOTAL_HEAP_SIZE           (8192)          // task stacks and queues come from here
#define configUSE_IDLE_HOOK             0
#define configUSE_TICK_HOOK             0
#define configENABLE_MPU                0                   // required by this port
#define INCLUDE_vTaskDelay              1                   // include vTaskDelay()

// halt on kernel errors, so you can find them with a debugger
#define configASSERT(x)  if (!(x)) { __asm volatile ("cpsid i"); for (;;) {} }

#endif