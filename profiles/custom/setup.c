#include "FreeRTOS.h"
#include "setup.h"

void PROFILE_setup(void) {
    UART_printf(MACRO_DEFINED_IN_CUSTOM_CONFIG);
}
