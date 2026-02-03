#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A", NULL, 0, 0, 4, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B", NULL, 0, 5, 9, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_C", NULL, 1, 0, 3, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_D", NULL, 1, 4, 8, NULL);

    vPrintMajorSubframes();
}