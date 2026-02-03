#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Tasks occupy the full subframe duration

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A", NULL, 0, 0, 10, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B", NULL, 1, 0, 10, NULL);

    vPrintMajorSubframes();
}