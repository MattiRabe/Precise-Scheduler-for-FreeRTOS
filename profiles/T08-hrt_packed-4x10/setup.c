#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_0", NULL, 0, 0, 3, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_1", NULL, 0, 3, 6, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_2", NULL, 0, 6, 10, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_3", NULL, 1, 0, 5, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_4", NULL, 1, 5, 10, NULL);

    vPrintMajorSubframes();
}