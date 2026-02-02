#include "FreeRTOS.h"
#include "setup.h"

//Make sure the scheduler starts even without tasks

void PROFILE_setup(void)
{
    /* No tasks */

    vPrintMajorSubframes();
}