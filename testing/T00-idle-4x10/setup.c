#include "FreeRTOS.h"
#include "setup.h"
#include "task.h"

#include "printf/printf.h"

// Make sure the scheduler starts even without tasks

void PROFILE_setup(void)
{
    /* No tasks */

    printf("[PASS] Task setup successful!\n");

    // printf("[FAIL] Fake failure reason\n");

    vPrintMajorSubframes();
}
