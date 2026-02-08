#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"
#include <stdio.h>

// Test scheduler with HRT tasks that overlap the end of a subframe (but do not overlap each other)

void PROFILE_setup(void)
{
    // HRT-0 overlaps the end of subframe 0 and the start of subframe 1
    if (xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0", NULL, 0, 8, 15, NULL) != pdTRUE) {
        printf("FAIL\n");
        return;
    }
    
    if (xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-1", NULL, 1, 6, 8, NULL) != pdTRUE) {
        printf("FAIL\n");
        return;
    }

    vPrintMajorSubframes();
}
