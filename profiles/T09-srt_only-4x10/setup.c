#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Scheduler without HRT. Best-effort behavior.

void PROFILE_setup(void)
{
    xTaskSrtCreate(prvSrtTaskSimulateWork,"SRT_A", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork,"SRT_B", NULL, 0, NULL);

    vPrintMajorSubframes();
}