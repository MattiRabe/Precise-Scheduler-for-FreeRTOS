#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"
#include "printf/printf.h"

// Test scheduler with overlapping HRT tasks

void PROFILE_setup(void)
{
    if (xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-0", NULL, 0, 2, 5, NULL) != pdTRUE) {
        printf("FAIL\n");
        return;
    }
    
    if (xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-1", NULL, 0, 1, 6, NULL) != pdTRUE) {
        printf("FAIL\n");
        return;
    }
    
    if (xTaskHrtCreate(prvHrtTaskSimulateWork, "HRT-2", NULL, 0, 5, 10, NULL) != pdTRUE) {
        printf("FAIL\n");
        return;
    }

    vPrintMajorSubframes();
}
