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

void PROFILE_setup(void) {

    /* Subframe 0 */
    xTaskHRTCreate(
        loop,      /* pxTaskCode */
        "HRT_Sensor",            /* pcName */
        NULL,                    /* pvParameters */
        0,                       /* ulSubframeId */
        0,                       /* ulStartTime */
        2,                       /* ulEndTime */
        &xHrtTask1               /* pxCreatedTask */
    );

    xTaskHRTCreate(
        loop,
        "HRT_Control",
        NULL,
        0,
        2,
        5,
        &xHrtTask2
    );

    xTaskHRTCreate(
        loop,
        "HRT_Actuator",
        NULL,
        0,
        5,
        8,
        &xHrtTask3
    );

    /* Subframe 1 */
    xTaskHRTCreate(
        loop,
        "HRT_Estimation",
        NULL,
        1,
        1,
        4,
        &xHrtTask4
    );

    xTaskHRTCreate(
        loop,
        "HRT_Safety",
        NULL,
        1,
        4,
        6,
        &xHrtTask5
    );

    vPrintMajorSubframes();
}
