#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <string.h>

#include "uart.h"
#include "printf/printf.h"


static StaticTask_t xIdleTaskTCB;
static StackType_t xIdleStack[ configMINIMAL_STACK_SIZE ];

/* User-allocated static stacks */
static StackType_t myHrtStack[configHRT_TASKS_STACK_SIZE];
static StackType_t mySrtStack[configSRT_TASKS_STACK_SIZE];

static StaticTask_t mainTask;
static StackType_t mainStack[256];


inline void putchar_(char c) { UART_putchar(c); }

void SystemInit(void) {
    UART_init();
}

__attribute__((weak)) void PROFILE_setup(void) {}


void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize ) 
{
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = xIdleStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetHrtStackMemory(StackType_t **ppxStackBuffer, uint32_t *pulStackSize) {
    *ppxStackBuffer = myHrtStack;                  // pointer
    *pulStackSize = configHRT_TASKS_STACK_SIZE;    // size
}

void vApplicationGetSrtStackMemory(StackType_t **ppxStackBuffer, uint32_t *pulStackSize) {
    *ppxStackBuffer = mySrtStack;
    *pulStackSize = configSRT_TASKS_STACK_SIZE;
}


void main(void * _) {
    UART_printf("Hello world!\n");

    /*
    //SysTick_TraceTest
    printf("\ntick rate = %lu\n", (unsigned long)configTICK_RATE_HZ);
    printf("\nSysTick LOAD = %lu\n", *(volatile uint32_t*)0xE000E014);
    printf("\nSysTick VAL  = %lu\n", *(volatile uint32_t*)0xE000E018);

    
    while (1) {
        uint64_t ticks = ullGetCpuTicks();    
        printf("\nCPU ticks: %llu\n", ticks);
        vTaskDelay(pdMS_TO_TICKS(1000));  
    }
    */

    vTaskDelete(NULL);
}


void _start(void)
{
    PROFILE_setup();

    xTaskCreateStatic(main, "main", 256, NULL, tskIDLE_PRIORITY + 1, mainStack, &mainTask);

    /* Start scheduler */
    vTaskStartScheduler();

    /* Should never reach here */
    for(;;);
}