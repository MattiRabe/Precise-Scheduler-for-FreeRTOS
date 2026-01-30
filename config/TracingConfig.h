#include <printf/printf.h>
#include "timer.h"

#define traceTASK_SWITCHED_IN() \
    printf("[TRACE] %08llu TASK %s\n", ullGetCpuTicks(), pxCurrentTCB->pcTaskName);

#define traceTASK_SWITCHED_OUT() \
    printf("[TRACE] %08llu TASK_END %s\n", ullGetCpuTicks(), pxCurrentTCB->pcTaskName);

// Timing every xTaskIncrementTick is needed to determine when to stop

#define traceENTER_xTaskIncrementTick() \
    printf("[TRACE] %08llu SysTick\n", ullGetCpuTicks())

#define traceRETURN_xTaskIncrementTick(_) \
    printf("[TRACE] %08llu SysTick_END\n", ullGetCpuTicks())

#define traceENTER_vTaskStartScheduler() \
    printf("[TASKS] %lu ", configSUBFRAME_DURATION); vPrintSubframesJson();

#define INCLUDE_vPrintSubframesJson 1

#define traceTASK_DEADLINE_MISS(task) \
    printf("Deadline miss!\n");
