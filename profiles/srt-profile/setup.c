#include "FreeRTOS.h"

#include "task.h"
#include "setup.h"
#include "uart.h"
#include "printf/printf.h"

HRTHandle_t xHrtTask1;
HRTHandle_t xHrtTask2;
HRTHandle_t xHrtTask3;
HRTHandle_t xHrtTask4;
HRTHandle_t xHrtTask5;

void other(void * _) {
    UART_printf("Hello from other task!\n");

    while (1) {}
}

void loop(void * _) {
    while(1){}    
}

extern TaskHandle_t pxCurrentTCB;

void PROFILE_setup(void) {
    /* Subframe 0 */
    xTaskSRTCreate(loop, "SRT-0-0", NULL, 0, &xHrtTask1);
    xTaskSRTCreate(loop, "SRT-0-1", NULL, 0, &xHrtTask2);
    xTaskSRTCreate(loop, "SRT-0-2", NULL, 0, &xHrtTask3);

    /* Subframe 1 */
    xTaskSRTCreate(loop, "SRT-1-0", NULL, 1, &xHrtTask4);
    xTaskSRTCreate(loop, "SRT-1-1", NULL, 1, &xHrtTask5);

    pxCurrentTCB = NULL; // todo: avoid setting this in task creation entirely

    vPrintMajorSubframes();
}
