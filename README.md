# 🕒 Precise Scheduler for FreeRTOS

## How to run the scheduler

To run the scheduler, execute the following commands:

```
make all
make run PROFILE=custom
```

## Description
This project extends FreeRTOS with a **deterministic, timeline-driven scheduler** designed for real-time systems.
The standard priority-based FreeRTOS scheduler is replaced by a **major frame / sub-frame structure**.

- The scheduler operates within a **major frame**, with a duration **defined at compile time** (e.g., 100 ms, 1 s).
- Each major frame is divided into sub-frames, smaller time windows that host groups of tasks
- Each sub-frame can contain multiple tasks with assigned timing and order.

Each task runs at predefined times in a global schedule, ensuring **predictable real-time** behavior and **repeatability** — without relying on dynamic priority changes.

### The scheduler supports two task classes:

#### 🧱 Hard Real-Time (HRT) tasks
**Hard Real-Time** tasks are executed in fixed time slots within a specific sub-frame of the major frame.

For each HRT task, the scheduler knows in advance: the sub-frame in which it must execute, the start time, and the end time (deadline).
An HRT task is spawned exactly at the beginning of its assigned slot and can either:
- run until completion if it finishes before its deadline, or
- be forcibly terminated by the scheduler if it exceeds its end time.

**N.B:** HRT tasks are **non-preemptive**, so once started, they cannot be interrupted by other tasks (except by deadline enforcement).

#### 🌿 Soft Real-Time (SRT) tasks
**Soft Real-Time** tasks are executed during the **idle time left by HRT tasks** inside each sub-frame. Note that they are scheduled in a **fixed, compile-time order** (e.g., Task_X → Task_Y → Task_Z), and can be preempted at any moment by an HRT task.

**N.B:** They are intended to execute best-effort work using the CPU time not consumed by HRT tasks, so there is no guarantee of completion within a major frame.

Task activation, execution order, and timing constraints are defined at compile time, enabling **predictable execution across different major frames**, meaning that at the end of each major frame the scheduler **replays the same timeline**, guaranteeing deterministic repetition. This approach follows the principles of **time-triggered architectures** and is particularly suited for systems where determinism and timing constraints are required.

## User API Reference
This section summarizes the APIs exposed to the user to configure and use the custom scheduler. The goal is to keep the interface as close as possible to standard FreeRTOS conventions, while enabling deterministic scheduling through HRT and SRT tasks.
Each task is associated with a predefined execution model and managed entirely by the scheduler.

### Hard Real-Time (HRT) Task APIs
---

```c
BaseType_t xTaskHrtCreate(
    TaskFunction_t pxTaskCode,
    const char *pcName,
    void *pvParameters,
    uint32_t ulSubframeId,
    uint32_t ulStartTime,
    uint32_t ulEndTime,
    HRTHandle_t *pxCreatedTask
);
```
This API creates a **Hard Real-Time** task scheduled inside a specific sub-frame of the major frame. The task is released **exactly at ulStartTime** and must finish **before ulEndTime**. If the deadline is exceeded, the task is terminated.

---

```c
BaseType_t xTaskHrtCreateStatic(
    TaskFunction_t pxTaskCode,
    const char *pcName,
    void *pvParameters,
    uint32_t ulSubframeId,
    uint32_t ulStartTime,
    uint32_t ulEndTime,
    HRTTask_t *pxTaskBuffer
);
```
This is the **static version** of ```xTaskHrtCreate()```, allowing the user to provide memory explicitly and avoid dynamic allocation.

### Soft Real-Time (SRT) Task APIs
---

```c
BaseType_t xTaskSrtCreate(
    TaskFunction_t pxTaskCode,
    const char *pcName,
    void *pvParameters,
    TaskHandle_t *pxCreatedTask
);
```
This API creates a **Soft Real-Time** task that executes during the idle time left by HRT tasks. Note that there is no start or end time, since SRT tasks are executed only when no HRT task is active.

---

```
BaseType_t xTaskSrtCreateStatic(
    TaskFunction_t pxTaskCode,
    const char *pcName,
    void *pvParameters,
    StaticTask_t *pxTaskBuffer
);
```
This is the **static version** of ```xTaskSrtCreate()```, allowing the user to provide memory explicitly and avoid dynamic allocation.

---
### 🛠 Utility APIs

```c
void vPrintMajorSubframes(void);
```
This API prints the configured major frame, sub-frames, and associated HRT tasks. It is useful for debugging and verifying the correctness of the timeline configuration.

### 🔁 Standard FreeRTOS APIs (Unmodified)
The following APIs **have not been modified** but are required to run the system correctly:

```c
void vTaskStartScheduler(void);
void vTaskDelete(TaskHandle_t xTaskToDelete);
```

## Scheduler Configuration Macros
| Category      | Purpose                   | Macros                                                                                  |
| ------------- | ------------------------- | --------------------------------------------------------------------------------------- |
| HRT Scheduler | Enable HRT support        | `configENABLE_HRT_SCHEDULER`                                                            |
| SRT Scheduler | Enable SRT support        | `configENABLE_SRT_SCHEDULER`                                                            |
| Timeline      | Major/Sub-frame structure | `configSUBFRAME_COUNT_PER_MAJOR`, `configSUBFRAME_DURATION`                             |
| HRT Tasks     | Static allocation & stack | `configSTATIC_HRT_TASK_COUNT`, `configHRT_TASKS_STACK_SIZE`, `configHRT_TASKS_PRIORITY` |
| SRT Tasks     | Static allocation & stack | `configSTATIC_SRT_TASK_COUNT`, `configSRT_TASKS_STACK_SIZE`, `configSRT_TASKS_PRIORITY` |

---

### Example Configuration

```c
void PROFILE_setup(void)
{
    /* Create HRT tasks */
    xTaskHrtCreate(
        prvHrtTaskSimulateWork,
        "HRT_Control",
        NULL,
        0,      /* Subframe ID */
        0,      /* Start time */
        5,      /* End time */
        NULL
    );

    xTaskHrtCreate(
        prvHrtTaskSimulateWork,
        "HRT_Actuator",
        NULL,
        0,
        5,
        10,
        NULL
    );

    /* Create SRT task */
    xTaskSrtCreate(
        prvSrtTaskSimulateWork,
        "SRT_Background",
        NULL,
        NULL
    );

    /* Print configured timeline */
    vPrintMajorSubframes();

    /* Start the scheduler */
    vTaskStartScheduler();
}
```

### 📤 Example Output

```text
[ 0 ] HRT_Control START
[ 3 ] HRT_Control END
[ 3 ] HRT_Actuator START
[ 7 ] HRT_Actuator END

[ 7 ] SRT_Background START
[ 9 ] SRT_Background END

[ 10 ] HRT_Estimation START
[ 14 ] HRT_Estimation END
[ 14 ] HRT_Safety START
[ 16 ] HRT_Safety deadline MISS! => terminated
```

## Support
This project is developed as part of a university assignment.
For support or questions, please use direct communication with the project authors for academic-related questions.
For support regarding usage details, please refer to the full documentation provided within the repository.

## Authors
- Stefano Falcetta (s348753)
- Cristian Sapia (s349451)
- Stefano Calandrella (s362143)
- Mattia Rabezzana (s358702)

## License
This project is released under the **MIT License**.
See the ```LICENSE``` file in the repository for details.