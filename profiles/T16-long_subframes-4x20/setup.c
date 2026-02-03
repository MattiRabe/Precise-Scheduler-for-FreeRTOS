#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Test whether the scheduler respects time constraints and deadlines with longer subframes.

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_0", NULL, 0, 0, 10, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT_1", NULL, 1, 0, 10, NULL);

    vPrintMajorSubframes();
}