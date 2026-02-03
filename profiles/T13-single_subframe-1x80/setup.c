#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Single subframe (80 ms), long HRT execution

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Long_1", NULL, 0, 0, 40, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_Long_2", NULL, 0, 40, 80, NULL);

    vPrintMajorSubframes();
}