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

static uint32_t ulSeedSRT = 67890;

static uint32_t prvLcgNext(uint32_t *pulSeed)
{
    *pulSeed = (*pulSeed * 1103515245U + 12345U) & 0x7FFFFFFFU;
    return *pulSeed;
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
    
    // Simple LCG
    uint32_t ulSeed = prvLcgNext(&ulSeedSRT);

    uint32_t ulRandom = ulSeed;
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
    
    vTaskDelete(NULL);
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
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-1", (void*) 8, 0, &xSrtTask2);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-2", (void*) 9, 0, &xSrtTask3);

    /* Subframe 1 */
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-1-0", NULL, 1, &xSrtTask4);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-1-1", NULL, 1, &xSrtTask5);


    vPrintMajorSubframes();
}
