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

    xTaskCreateStatic(main, "main", 256, NULL, tskIDLE_PRIORITY + 1, mainStack, &mainTask);

    vTaskStartScheduler();

    while (1) {};
}

void SystemInit(void) {
    UART_init();
}

