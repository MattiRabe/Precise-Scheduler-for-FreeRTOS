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

    while(1){}
}

void loop(void * _) {
    while(1){}    
}

void PROFILE_setup(void) {

    BaseType_t ret;

    /* Subframe 0 */
    ret=xTaskHRTCreate(
        loop,                    /* pxTaskCode */
        "HRT_Sensor",            /* pcName */
        NULL,                    /* pvParameters */
        1,                       /* ulSubframeId */
        8,                       /* ulStartTime */
        10,                      /* ulEndTime */
        &xHrtTask1               /* pxCreatedTask */
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask1));
    } else { printf("\nHRT_Sensor  | Scheduling failed");
    }

    ret=xTaskHRTCreate(
        loop,
        "HRT_Control",
        NULL,
        0,
        4,
        5,
        &xHrtTask2
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask2));
    } else { printf("\nHRT_Control | Scheduling failed", pcTaskGetName((TaskHandle_t)xHrtTask2));
    }

    ret=xTaskHRTCreate(
        loop,
        "HRT_Actuator",
        NULL,
        0,
        1,
        7,
        &xHrtTask3
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask3));
    } else { printf("\nHRT_Actuator  | Scheduling failed", pcTaskGetName((TaskHandle_t)xHrtTask3));
    }

    /* Subframe 1 */
    ret=xTaskHRTCreate(
        loop,
        "HRT_Estimation",
        NULL,
        1,
        1,
        5,
        &xHrtTask4
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask4));
    } else { printf("\nHRT_Estimation  | Scheduling failed", pcTaskGetName((TaskHandle_t)xHrtTask4));
    }

    ret=xTaskHRTCreate(
        loop,
        "HRT_Safety",
        NULL,
        1,
        4,
        6,
        &xHrtTask5
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask5));
    } else { printf("\nHRT_Safety  | Scheduling failed", pcTaskGetName((TaskHandle_t)xHrtTask5));
    }

    vPrintMajorSubframes();
}
