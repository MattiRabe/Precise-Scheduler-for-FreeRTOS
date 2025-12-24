#include "FreeRTOS.h"

#include "task.h"
#include "setup.h"
#include "uart.h"
#include "printf/printf.h"

HRTHandle_t xHrtTask1, xHrtTask2, xHrtTask3, xHrtTask4, xHrtTask5, xHrtTask6;

void other(void * _) {
    UART_printf("Hello from other task!\n");

    while(1){}
}

void loop(void * _) {
    printf("[ %lu ] %s START\n", xTaskGetTickCount(), pcTaskGetName(NULL));
    
    while(1){}    
}

/**
 * @brief Generic work simulation function for HRT tasks
 * Uses simple LCG for random duration generation
 * @param pvParameters Pointer to HRTTask_t structure
 */
static void simulateWork(void *pvParameters)
{
    TickType_t xStartTick = xTaskGetTickCount();
    HRTHandle_t pxTask = (HRTHandle_t) xTaskGetCurrentTaskHandle();

    printf("[ %lu ] %s START\n", xStartTick, pcTaskGetName(NULL));
    
    // Compute max duration
    uint32_t ulMaxDuration = pxTask->ulEndTime - pxTask->ulStartTime;
    
    // Random duration between 1 and ulMaxDuration (never 0)
    static uint32_t ulSeed = 12345;
    ulSeed = (ulSeed * 1103515245U + 12345U) & 0x7FFFFFFFU;
    uint32_t ulRandomDuration = 1 + (ulSeed % ulMaxDuration);
    
    // Busy-waiting for random duration
    TickType_t xEndTime = xStartTick + ulRandomDuration;
    while (xTaskGetTickCount() < xEndTime) {
        /* Empty loop simulates computational work */
    }

    printf("[ %lu ] %s END\n", xTaskGetTickCount(), pcTaskGetName(NULL));
    
    vTaskDelete(NULL);
}

void PROFILE_setup(void) {
    xTaskHrtCreate(simulateWork, "HRT_Control", NULL, 0, 0, 5, &xHrtTask1);
    xTaskHrtCreate(simulateWork, "HRT_Actuator", NULL, 0, 1, 7, &xHrtTask2);
    
    xTaskHrtCreate(simulateWork, "HRT_Estimation", NULL, 1, 1, 5, &xHrtTask3);
    xTaskHrtCreate(simulateWork, "HRT_Safety", NULL, 1, 4, 6, &xHrtTask4);
    xTaskHrtCreate(simulateWork, "HRT_Sensor", NULL, 1, 8, 10, &xHrtTask5);

    xTaskHrtCreate(simulateWork, "HRT_Static", NULL, 2, 0, 10, &xHrtTask6);

    vPrintMajorSubframes();
}
