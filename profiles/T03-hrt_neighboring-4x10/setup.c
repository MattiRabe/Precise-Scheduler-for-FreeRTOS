#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Check: exact boundaries, no overlap, correct restart

void PROFILE_packed_hrt(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A", NULL, 0, 5, 10, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B", NULL, 1, 0, 5, NULL);

    vPrintMajorSubframes();
}