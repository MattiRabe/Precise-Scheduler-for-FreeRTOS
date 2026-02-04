#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Single subframe (80 ms), mixed HRT and SRT tasks

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A", NULL, 0, 0, 30, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B", NULL, 0, 30, 60, NULL);

    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT_0", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT_1", NULL, 0, NULL);

    vPrintMajorSubframes();
}
