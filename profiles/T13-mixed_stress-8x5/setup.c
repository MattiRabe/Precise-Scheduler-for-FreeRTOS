#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Stress scheduler with short subframes and HRT/SRT tasks in each subframe

void PROFILE_setup(void)
{
    for (int i = 0; i < configSUBFRAME_COUNT_PER_MAJOR; i++) {
        xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0", NULL, i, 0, 2, NULL);
        xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-1", NULL, i, 4, 5, NULL);

        xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-A", NULL, i, NULL);
        xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-B", NULL, i, NULL);
    }

    vPrintMajorSubframes();
}