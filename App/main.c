#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <string.h>

#include "uart.h"

__attribute__((weak)) void PROFILE_setup(void) {}

void main(void * _) {
    UART_printf("Hello world!\n");

    while (1) {}
}

void _start(void)
{
    PROFILE_setup();
    
    xTaskCreate(main, "main", 256, NULL, tskIDLE_PRIORITY + 1, NULL);

    vTaskStartScheduler();

    while (1) {};
}

void SystemInit(void) {
    UART_init();
}
