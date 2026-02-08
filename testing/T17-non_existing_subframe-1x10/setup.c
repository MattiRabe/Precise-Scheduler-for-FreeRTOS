#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"
#include <stdio.h>

// Test scheduler with HRT tasks placed in non-existing subframes (invalid configuration)

void PROFILE_setup(void)
{
    if (xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0", NULL, 0, 1, 3, NULL) != pdTRUE) {
        printf("FAIL\n");
        return;
    }
    
    // Invalid subframe ID (2)
    if (xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-1", NULL, 2, 5, 7, NULL) != pdTRUE) {
        printf("FAIL\n");
        return;
    }
    
    vPrintMajorSubframes();
}
