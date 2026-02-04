#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Tasks that start at tick 0. Tasks that finish exactly at deadline.

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateInfiniteWork, "HRT_0", NULL, 0, 0, 5, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateInfiniteWork, "HRT_1", NULL, 1, 6, 10, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateInfiniteWork, "HRT_2", NULL, 2, 1, 9, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateInfiniteWork, "HRT_3", NULL, 3, 0, 10, NULL);

    vPrintMajorSubframes();
}
