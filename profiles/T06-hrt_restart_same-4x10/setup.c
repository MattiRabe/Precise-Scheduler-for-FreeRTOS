#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Same task. Same slot. Different subframes.

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork,"HRT_RESTART", NULL,0, 2, 6, NULL);
    
    xTaskHrtCreate(prvHrtTaskSimulateWork,"HRT_RESTART", NULL,1, 2, 6, NULL);

    vPrintMajorSubframes();
}