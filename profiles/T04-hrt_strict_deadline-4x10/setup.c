#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Very short deadline

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A", NULL, 0, 0, 2, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B", NULL, 0, 2, 4, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_C", NULL, 1, 0, 1, NULL); 
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_D", NULL, 1, 1, 3, NULL);

    vPrintMajorSubframes();
}