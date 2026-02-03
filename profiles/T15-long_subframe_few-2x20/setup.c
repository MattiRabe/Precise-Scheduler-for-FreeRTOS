#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Few long subframes and long-duration HRT tasks.

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_0", NULL, 0, 0, 20, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_1", NULL, 1, 0, 20, NULL);

    vPrintMajorSubframes();
}