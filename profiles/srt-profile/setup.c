#include "FreeRTOS.h"

#include "task.h"
#include "setup.h"
#include "uart.h"
#include "printf/printf.h"

SRTHandle_t xSrtTask1;
SRTHandle_t xSrtTask2;
SRTHandle_t xSrtTask3;
SRTHandle_t xSrtTask4;
SRTHandle_t xSrtTask5;

void other(void * _) {
    printf("Hello from other task!\n");

    while (1) {}
}

void loop(void * num) {
    printf("Hi! %s\n", pcTaskGetName(NULL));

    while ((xTaskGetTickCount()) % 10 != (uint32_t) num) {}

    vTaskDelete(NULL);

}

extern TaskHandle_t pxCurrentTCB;

void PROFILE_setup(void) {
    /* Subframe 0 */
    xTaskHrtCreate(other, "HRT0", NULL, 0, 1, 3, NULL);

    
    xTaskSrtCreate(      loop,  // function
                    "SRT-0-0",  // name
                    (void*) 4,  // parameters
                            0,  // subframe
                    &xSrtTask1  // handle
            );
    xTaskSrtCreate(loop, "SRT-0-1", (void*) 8, 0, &xSrtTask2);
    xTaskSrtCreate(loop, "SRT-0-2", (void*) 9, 0, &xSrtTask3);

    /* Subframe 1 */
    xTaskSrtCreate(loop, "SRT-1-0", NULL, 1, &xSrtTask4);
    xTaskSrtCreate(loop, "SRT-1-1", NULL, 1, &xSrtTask5);


    vPrintMajorSubframes();
}
