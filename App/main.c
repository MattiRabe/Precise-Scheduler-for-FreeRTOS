#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <string.h>

#include "uart.h"
#include "printf/printf.h"

inline void putchar_(char c) { UART_putchar(c); }

static uint32_t uxRandState = 1;

int rand(void)
{
    uxRandState = (uxRandState * 1103515245U + 12345U) & 0x7FFFFFFFU;
    return (int) uxRandState;
}

static StaticTask_t mainTask;
static StackType_t mainStack[256];

void SystemInit(void) {
    UART_init();
}

void main(void * _) {
    UART_printf("Hello world!\n");

    vTaskDelete(NULL);
}

__attribute__((weak)) void PROFILE_setup(void) {

    uint8_t x = ucPortCountLeadingZeros(rand() & 0x7FFFFFFF);

    xTaskCreateStatic(main, "main", 256, NULL, tskIDLE_PRIORITY + 1, mainStack, &mainTask);
}

void _start(void) {
    /* Create profile tasks */
    PROFILE_setup();

    /* Start scheduler */
    vTaskStartScheduler();

    /* Should never reach here */
    for(;;);
}
