#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// HRT occupies full subframe preventing SRT execution

void PROFILE_setup(void)
{

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A1", NULL, 1, 0, 4, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A2", NULL, 1, 4, 10, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-0-1", NULL, 0, NULL);

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B1", NULL, 1, 0, 10, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork, "SRT-1-1", NULL, 0, NULL);

    vPrintMajorSubframes();
}
