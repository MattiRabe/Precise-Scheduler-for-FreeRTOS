#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Single subframe (40 ms), HRT restart at deadline

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_R", NULL, 0, 0, 20, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_R", NULL, 0, 20, 40, NULL);

    vPrintMajorSubframes();
}