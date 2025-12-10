#include "FreeRTOS.h"

#include "task.h"
#include "setup.h"

void other(void * _) {
    UART_printf("Hello from other task!\n");

    while (1) {}
}

void PROFILE_setup(void) {
    UART_printf(MACRO_DEFINED_IN_CUSTOM_CONFIG);

    xTaskCreate(other, "other", 256, NULL, tskIDLE_PRIORITY + 1, NULL);
}
