#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Double the number of subframes
// Verify that the scheduler correctly handles larger major cycles and non-overlapping HRTs.

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_0", NULL, 0, 0, 5, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_1", NULL, 4, 0, 5, NULL);

    vPrintMajorSubframes();
}