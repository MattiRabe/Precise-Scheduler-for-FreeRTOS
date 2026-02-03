#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// SRT must only run outside HRT

void PROFILE_setup(void)
{
    xTaskHrtCreate(prvHrtTaskSimulateWork,"HRT_SHORT", NULL,0, 0, 2, NULL);

    xTaskSrtCreate(prvSrtTaskSimulateWork,"SRT_1", NULL, 0, NULL);
    xTaskSrtCreate(prvSrtTaskSimulateWork,"SRT_2", NULL, 0, NULL);

    vPrintMajorSubframes();
}