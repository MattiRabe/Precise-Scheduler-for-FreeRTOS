#define configSUBFRAME_COUNT_PER_MAJOR  4
#define configSUBFRAME_DURATION pdMS_TO_TICKS(10)

#define configMAX_HRT_TASK_COUNT 16
#define configMAX_SRT_TASK_COUNT 16

#define configSRT_TASKS_STACK_SIZE 512
#define configHRT_TASKS_STACK_SIZE 256

#define configHRT_TASKS_PRIORITY 7
#define configSRT_TASKS_PRIORITY 5