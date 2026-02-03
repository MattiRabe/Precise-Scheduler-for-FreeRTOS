#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

// Stress schedulers with many small subframes and HRT tasks in almost all minors.

void PROFILE_setup(void)
{
    for (int i=0; i<8; i++) {
        xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT", NULL, i, 0, 5, NULL);
    }

    vPrintMajorSubframes();
}