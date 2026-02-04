#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Single subframe (40 ms), HRT restart at deadline

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_R1", NULL, 0, 0, 10, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_R1", NULL, 0, 20, 40, NULL);

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A1", NULL, 0, 2, 4, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A2", NULL, 0, 6, 8, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-1", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-2", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-3", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-4", NULL, 0, NULL);

    vPrintMajorSubframes();
}
