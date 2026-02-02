#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include <string.h>

#include "uart.h"
#include "printf/printf.h"

inline void putchar_(char c) { UART_putchar(c); }

static uint32_t uxRandState = 1;

int rand(void)
{
    uxRandState = (uxRandState * 1103515245U + 12345U) & 0x7FFFFFFFU;
    return (int) uxRandState;
}

static StaticTask_t mainTask;
static StackType_t mainStack[256];

void SystemInit(void) {
    UART_init();
}

void main(void * _) {
    UART_printf("Hello world!\n");

    vTaskDelete(NULL);
}

__attribute__((weak)) void PROFILE_setup(void) {

    uint8_t x = ucPortCountLeadingZeros(rand() & 0x7FFFFFFF);

    xTaskCreateStatic(main, "main", 256, NULL, tskIDLE_PRIORITY + 1, mainStack, &mainTask);
}


void _start(void) {
    /* Create profile tasks */
    PROFILE_setup();

    //PROFILE_single_hrt();
    /* Start scheduler */
    vTaskStartScheduler();

    /* Should never reach here */
    for(;;);
}



static uint32_t ulSeedHRT = 12345;
static uint32_t ulSeedSRT = 67890;

static uint32_t prvLcgNext(uint32_t ulSeedTask)
{
    return (ulSeedTask * 1103515245U + 12345U) & 0x7FFFFFFFU;
}

/**
 * @brief Generic work simulation function for HRT tasks
 * Uses simple LCG for random duration generation
 * @param pvParameters Pointer to HRTTask_t structure
 */
void prvHrtTaskSimulateWork(void *pvParameters)
{
    (void) pvParameters;

    TickType_t xStartTick = xTaskGetTickCount();
    HRTHandle_t pxTask = (HRTHandle_t) xTaskGetCurrentTaskHandle();

    printf("[ %lu ] %s START\n", xStartTick, pcTaskGetName(NULL));
    
    // Compute max duration
    uint32_t ulMaxDuration = pxTask->ulEndTime - pxTask->ulStartTime;
    
    // Random duration between 1 and ulMaxDuration (never 0)
    uint32_t ulSeed = prvLcgNext(ulSeedHRT);
    uint32_t ulRandomDuration = 1 + (ulSeed % ulMaxDuration);
    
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
void prvSrtTaskSimulateWork(void *pvParameters)
{
    (void) pvParameters;

    TickType_t xStartTick = xTaskGetTickCount();
    HRTHandle_t pxTask = (HRTHandle_t) xTaskGetCurrentTaskHandle();

    printf("[ %lu ] %s START\n", xStartTick, pcTaskGetName(NULL));
    
    // Simple LCG
    uint32_t ulSeed = prvLcgNext(ulSeedSRT);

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
}