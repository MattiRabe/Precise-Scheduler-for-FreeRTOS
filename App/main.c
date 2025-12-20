#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <string.h>

#include "uart.h"
#include "printf/printf.h"

inline void putchar_(char c) { UART_putchar(c); }

static StaticTask_t xIdleTaskTCB;
static StackType_t xIdleStack[ configMINIMAL_STACK_SIZE ];


void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize ) 
{
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = xIdleStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}


//Stacks management

/* User-allocated static stacks */
static StackType_t myHrtStack[configHRT_TASKS_STACK_SIZE];

void vApplicationGetHrtStackMemory(StackType_t **ppxStackBuffer, uint32_t *pulStackSize) {
    *ppxStackBuffer = myHrtStack;                  // pointer
    *pulStackSize = configHRT_TASKS_STACK_SIZE;    // size
}


static StackType_t mySrtStack[configSRT_TASKS_STACK_SIZE];

void vApplicationGetSrtStackMemory(StackType_t **ppxStackBuffer, uint32_t *pulStackSize) {
    *ppxStackBuffer = mySrtStack;
    *pulStackSize = configSRT_TASKS_STACK_SIZE;
}


__attribute__((weak)) void PROFILE_setup(void) {}

void main(void * _) {
    UART_printf("Hello world!\n");
    
    vTaskDelete(NULL);
}

static StaticTask_t mainTask;
static StackType_t mainStack[256];

void _start(void)
{
    PROFILE_setup();

    // vApplicationGetHrtStackMemory(&pxHrtStack, &ulHrtStackSize);
    // vApplicationGetSrtStackMemory(&pxSrtStack, &ulSrtStackSize);

    xTaskCreateStatic(main, "main", 256, NULL, tskIDLE_PRIORITY + 1, mainStack, &mainTask);

    vTaskStartScheduler();

    // Code should never reach here
    while (1) {};
}

void SystemInit(void) {
    UART_init();
}

