#include "FreeRTOS.h"
#include "task.h"
#include "setup.h"

HRTHandle_t xHrtTask1, xHrtTask2, xHrtTask3, xHrtTask4, xHrtTask5, xHrtTask6;
SRTHandle_t xSrtTask1, xSrtTask2, xSrtTask3;

void other(void * _) {
    UART_printf("Hello from other task!\n");

    while(1){}
}

void loop(void * _) {
    printf("[ %lu ] %s START\n", xTaskGetTickCount(), pcTaskGetName(NULL));
    
    while(1){}    
}


void PROFILE_setup(void) {

    //HRT Tasks 
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Control", NULL, 0, 0, 5, &xHrtTask1);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Actuator", NULL, 0, 2, 7, &xHrtTask2);
    
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Estimation", NULL, 1, 1, 5, &xHrtTask3);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Safety", NULL, 1, 4, 6, &xHrtTask4);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Sensor", NULL, 1, 8, 10, &xHrtTask5);

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Static", NULL, 2, 0, 10, &xHrtTask6);

    //SRT Tasks 
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-0", (void*) 8, 0, &xSrtTask1);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-1", (void*) 9, 0, &xSrtTask2);

    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-1-0", NULL, 1, &xSrtTask3);

    vPrintMajorSubframes();
}