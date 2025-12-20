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
    printf("Running task: %s\n", pcTaskGetName(NULL));
    
    while(1){}    
}

void PROFILE_setup(void) {

    BaseType_t ret;

    static HRTTask_t hrtTCB1;

    printf("%p\n", xTaskHrtCreateStatic(loop, "HRT_Static", NULL, 2, 0, 10, &hrtTCB1));

    /* Subframe 0 */
    ret=xTaskHrtCreate(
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

    ret=xTaskHrtCreate(
        loop,
        "HRT_Control",
        NULL,
        0,
        4,
        5,
        &xHrtTask2
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask2));
    } else { printf("\nHRT_Control | Scheduling failed");
    }

    ret=xTaskHrtCreate(
        loop,
        "HRT_Actuator",
        NULL,
        0,
        1,
        7,
        &xHrtTask3
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask3));
    } else { printf("\nHRT_Actuator  | Scheduling failed");
    }

    /* Subframe 1 */
    ret=xTaskHrtCreate(
        loop,
        "HRT_Estimation",
        NULL,
        1,
        1,
        5,
        &xHrtTask4
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask4));
    } else { printf("\nHRT_Estimation  | Scheduling failed");
    }

    ret=xTaskHrtCreate(
        loop,
        "HRT_Safety",
        NULL,
        1,
        4,
        6,
        &xHrtTask5
    );

    if (ret==pdTRUE) { printf("\n%s  | Successfully Scheduled", pcTaskGetName((TaskHandle_t)xHrtTask5));
    } else { printf("\nHRT_Safety  | Scheduling failed");
    }

    vPrintMajorSubframes();
}
