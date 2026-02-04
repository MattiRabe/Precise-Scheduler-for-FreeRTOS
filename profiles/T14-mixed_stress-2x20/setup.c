#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Stress schedulers with long subframes and HRT/SRT tasks in each subframe.

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0-1", NULL, 0, 0, 2, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0-2", NULL, 0, 7, 9, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0-3", NULL, 0, 12, 15, NULL);

    xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-A", NULL, 0, NULL);
    xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-B", NULL, 0, NULL);
    xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-C", NULL, 0, NULL);

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-1-1", NULL, 1, 1, 8, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-1-2", NULL, 1, 16, 18, NULL);

    xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-A", NULL, 1, NULL);
    xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-B", NULL, 1, NULL);
    xTaskSrtCreate(prvHrtTaskSimulateWork, "SRT-C", NULL, 1, NULL);

    vPrintMajorSubframes();
}
