#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Tasks that start at tick 0. Tasks that finish exactly at deadline.

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork,"HRT_START", NULL, 0, 0, 3, NULL);
    xTaskHrtCreate(prvHrtTaskSimulateWork,"HRT_END", NULL,0, 7, 10, NULL);

    vPrintMajorSubframes();
}
