#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A", NULL, 0, 0, 5, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B", NULL, 1, 0, 5, NULL);

    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT_0", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT_1", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT_2", NULL, 1, NULL);

    vPrintMajorSubframes();
}