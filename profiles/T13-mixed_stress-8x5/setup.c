#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Stress schedulers with small subframes and HRT/SRT tasks in each subframe.

void PROFILE_setup(void)
{
    for (int i=0; i< configSUBFRAME_COUNT_PER_MAJOR; i++) {
        xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0", NULL, i, 0, 2, NULL);
        xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-1", NULL, i, 4, 5, NULL);

        xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-A", NULL, i, NULL);
        xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-B", NULL, i, NULL);
    }

    vPrintMajorSubframes();
}