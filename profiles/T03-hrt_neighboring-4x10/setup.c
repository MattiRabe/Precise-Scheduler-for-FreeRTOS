#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Check: exact boundaries, no overlap, correct restart

void PROFILE_packed_hrt(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_A", NULL, 0, 8, 10, NULL);
    
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_B", NULL, 1, 0, 5, NULL);

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_C1", NULL, 2, 2, 5, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_C2", NULL, 2, 5, 8, NULL);

    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_D1", NULL, 2, 0, 5, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_D2", NULL, 2, 5, 10, NULL);

    vPrintMajorSubframes();
}
