#include "FreeRTOS.h"

#include "task.h"
#include "setup.h"
#include "uart.h"
#include "printf/printf.h"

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

/**
 * @brief Generic work simulation function for HRT tasks
 * Uses simple LCG for random duration generation
 * @param pvParameters Pointer to HRTTask_t structure
 */
static void prvHrtTaskSimulateWork(void *pvParameters)
{
    (void) pvParameters;

    TickType_t xStartTick = xTaskGetTickCount();
    HRTHandle_t pxTask = (HRTHandle_t) xTaskGetCurrentTaskHandle();

    printf("[ %lu ] %s START\n", xStartTick, pcTaskGetName(NULL));
    
    // Compute max duration
    uint32_t ulMaxDuration = pxTask->ulEndTime - pxTask->ulStartTime;
    
    // Random duration between 0 and ulMaxDuration
    uint32_t ulRandomDuration = rand() % ulMaxDuration;
    
    // Busy-waiting for random duration
    TickType_t xEndTime = xStartTick + ulRandomDuration;
    while (xTaskGetTickCount() < xEndTime) {
        /* Empty loop simulates computational work */
    }

    printf("[ %lu ] %s END\n", xTaskGetTickCount(), pcTaskGetName(NULL));
}

/**
 * @brief Generic work simulation function for SRT tasks
 * @param pvParameters Pointer to HRTTask_t structure
 */
static void prvSrtTaskSimulateWork(void *pvParameters)
{
    (void) pvParameters;

    TickType_t xStartTick = xTaskGetTickCount();
    HRTHandle_t pxTask = (HRTHandle_t) xTaskGetCurrentTaskHandle();

    printf("[ %lu ] %s START\n", xStartTick, pcTaskGetName(NULL));
    
    uint32_t ulRandom = rand();
    if (ulRandom == 0) ulRandom = 1;    // avoid ulRandom = 0

    // Use CLZ to obtain a well-distributed workload
    // logarithmic distribution (avoid uniform distribution to be more realistic)
    uint8_t ucLeadingZeros = ucPortCountLeadingZeros(ulRandom);

    /*
     * Convert CLZ into a work duration:
     * - small number -> many leading zeros -> long work
     * - large number -> few leading zeros  -> short work
     */
    TickType_t xWorkTicks = (TickType_t)(ucLeadingZeros + 1);
    
    // Busy-waiting for random duration
    TickType_t xEndTime = xStartTick + xWorkTicks;
    while (xTaskGetTickCount() < xEndTime) {
        /* Empty loop simulates computational work */
    }

    printf("[ %lu ] %s END\n", xTaskGetTickCount(), pcTaskGetName(NULL));
}

void PROFILE_setup(void) {

    /* HRT Tasks */
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Control", NULL, 0, 0, 5, &xHrtTask1);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Actuator", NULL, 0, 2, 7, &xHrtTask2);
    
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Estimation", NULL, 1, 1, 5, &xHrtTask3);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Safety", NULL, 1, 4, 6, &xHrtTask4);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Sensor", NULL, 1, 8, 10, &xHrtTask5);

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Static", NULL, 2, 0, 10, &xHrtTask6);

    /* SRT Tasks */
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-0", (void*) 8, 0, &xSrtTask1);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-1", (void*) 9, 0, &xSrtTask2);

    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-1-0", NULL, 1, &xSrtTask3);

    vPrintMajorSubframes();
}
