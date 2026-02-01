#include "FreeRTOS.h"

#include "task.h"
#include "setup.h"
#include "uart.h"
#include "printf/printf.h"

SRTHandle_t xSrtTask1, xSrtTask2, xSrtTask3, xSrtTask4, xSrtTask5;

void other(void * _) {
    printf("Hello from other task!\n");

    while(1){}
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
    
    // Use CLZ to obtain a well-distributed workload
    // logarithmic distribution (avoid uniform distribution to be more realistic)
    uint8_t ucLeadingZeros = ucPortCountLeadingZeros(rand());

    /*
     * Convert CLZ into a work duration:
     * - small number -> many leading zeros -> long work
     * - large number -> few leading zeros  -> short work
     */
    TickType_t xWorkTicks = (TickType_t) ucLeadingZeros;
    
    // Busy-waiting for random duration
    TickType_t xEndTime = xStartTick + xWorkTicks;
    while (xTaskGetTickCount() < xEndTime) {
        /* Empty loop simulates computational work */
        // todo: make this count actual time spent running.
    }

    printf("[ %lu ] %s END\n", xTaskGetTickCount(), pcTaskGetName(NULL));
    
}

extern TaskHandle_t pxCurrentTCB;

void PROFILE_setup(void) {
    /* Subframe 0 */
    xTaskHrtCreate(other, "HRT0", NULL, 0, 1, 3, NULL);

    
    xTaskSrtCreate(      prvSrtTaskSimulateWork,  // function
                    "SRT-0-0",  // name
                    (void*) 4,  // parameters
                            0,  // subframe
                    &xSrtTask1  // handle
            );
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-1", NULL, 0, &xSrtTask2);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-2", NULL, 0, &xSrtTask3);

    /* Subframe 1 */
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-1-0", NULL, 1, &xSrtTask4);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-1-1", NULL, 1, &xSrtTask5);


    vPrintMajorSubframes();
}
