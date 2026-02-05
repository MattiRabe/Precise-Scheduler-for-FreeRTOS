# 🕒 Precise Scheduler for FreeRTOS

## How to run the scheduler

To run the scheduler, execute the following commands:

```
make run PROFILE=name
```

- where *name* is the name of the profile you want to run.

## Profile configuration framework

This repository includes a small interactive Python configuration framework that helps you create run-time profiles for the scheduler. The script guides you through selecting timeline parameters (sub-frame count and duration), choosing static vs dynamic allocation, and interactively adding HRT and SRT tasks with their parameters. When you save, the tool generates the necessary profile files and places them in the `profiles/` directory.


### Dependencies

Requires Python 3.9+.

The interactive script requires a couple of Python packages. The simplest way to install them is with a virtual environment and the provided `requirements.txt`:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install --upgrade pip
pip install -r requirements.txt
```

### Quick usage

- Run the interactive configurator with the Make target or directly:

    - `make profile`
    - `python3 scripts/profile.py`

- Follow the on-screen prompts to pick allocation type, sub-frame topology and to add HRT/SRT tasks.
- When you choose "Save and exit" the script creates a new profile folder (named automatically, e.g. `python-profile0`) under `profiles/` and writes at least:
    - `CustomConfig.h` — profile-specific configuration macros (sub-frame counts, allocation flags, etc.)
    - `setup.c` — a C source file that instantiates the tasks you defined using the correct static/dynamic APIs.

### How it integrates with the build

- Generated profiles live in `profiles/<profile-name>/` and are picked up by the Makefile: use `make run PROFILE=<profile-name>` to build and run the created profile.
- The generated `CustomConfig.h` and `setup.c` are already arranged so they are included by the build rules in this repository.

### Best practices

- Use the interactive tool during development to quickly iterate timeline layouts and task placements.
- Prefer static allocation for HRT profiles to avoid heap-related indeterminism in production systems.
- Keep profile names and generated files under `profiles/` so they can be versioned or ignored as you prefer (the repository `.gitignore` contains `profiles/*` by default).


## Project description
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

This section lists the configuration macros used to enable and tune the timeline-driven scheduler. They control which sub-systems are active (HRT vs SRT), the major/sub-frame topology, memory allocation modes, task stack sizes and priorities, and debug helpers. Many of these macros live in profile-specific headers or in the project's `config/` files and should be set per-profile to reflect the timing and resource needs of your application.

| Macro / Group | Purpose | Example / Typical value | Notes |
| --- | --- | ---: | --- |
| `configENABLE_HRT_SCHEDULER` | Enable Hard Real-Time (HRT) scheduler support (strict time-slot tasks). | `1` / `0` | When enabled, HRT tasks are created and executed in fixed sub-frame slots. Can be used independently of SRT. |
| `configENABLE_SRT_SCHEDULER` | Enable Soft Real-Time (SRT) scheduler support (best-effort background tasks). | `1` / `0` | SRT tasks run during idle time inside sub-frames and are preemptible by HRT tasks. Can be used independently of HRT. |
| `configSUBFRAME_COUNT_PER_MAJOR` | Number of sub-frames per major frame. | `4`, `10`, `20`, etc. | Combined with `configSUBFRAME_DURATION` to define the major frame duration. |
| `configSUBFRAME_DURATION` | Duration of each sub-frame (milliseconds). | `25` ms, `100` ms | Major frame = `configSUBFRAME_COUNT_PER_MAJOR * configSUBFRAME_DURATION`. Set in ms at compile-time. |
| `configSUPPORT_STATIC_ALLOCATION` | Enable static task allocation support (FreeRTOS). | `1` / `0` | If enabled, the static APIs may be used to avoid dynamic heap usage. |
| `configSUPPORT_DYNAMIC_ALLOCATION` | Enable dynamic task allocation support (FreeRTOS). | `1` / `0` | If enabled, dynamic task creation APIs (and heap) are available. |
| `configKERNEL_PROVIDED_STATIC_MEMORY` | When enabled, kernel supplies application static memory buffers. | `1` / `0` | If enabled, the scheduler expects user to provide statically allocated control structures; interacts with the static allocation macros below. |
| `configHRT_TASKS_STACK_SIZE` | Stack size for HRT tasks (words/bytes depending on port). | `configMINIMAL_STACK_SIZE * 2` | Size used when creating HRT tasks (static/dynamic depending on allocation mode). |
| `configSRT_TASKS_STACK_SIZE` | Stack size for SRT tasks. | `configMINIMAL_STACK_SIZE` | Size used for SRT task creation. |
| `configHRT_TASKS_PRIORITY` | Default priority for HRT tasks. | `configMAX_PRIORITIES - 1` | HRT tasks should be higher priority than SRT taks. |
| `configSRT_TASKS_PRIORITY` | Default priority for SRT tasks. | `tskIDLE_PRIORITY + 1` | SRT tasks should be lower priority than HRT tasks. |
| `INCLUDE_vPrintSubframes` | Enable printing of configured subframes (human-readable). | `1` / `0` | Debugging flag — not intended for production builds. |
| `INCLUDE_vPrintSubframesJson` | Enable printing subframes in JSON format. | `1` / `0` | Useful for automated parsing / tooling during testing. |

### Short description

- Enable flags (`configENABLE_HRT_SCHEDULER`, `configENABLE_SRT_SCHEDULER`): toggle independent scheduler components. You can enable only HRT, only SRT, or both. HRT is for strictly-timed slots; SRT is for background best-effort tasks that use the leftover time inside sub-frames.

- Timeline parameters (`configSUBFRAME_COUNT_PER_MAJOR`, `configSUBFRAME_DURATION`): together they define the major frame. Example: `configSUBFRAME_COUNT_PER_MAJOR = 4` and `configSUBFRAME_DURATION = 25` ms yields a major frame of 100 ms. These are compile-time constants that determine the timing grid used by the scheduler.

- Allocation support (`configSUPPORT_STATIC_ALLOCATION`, `configSUPPORT_DYNAMIC_ALLOCATION`, `configKERNEL_PROVIDED_STATIC_MEMORY`): control whether tasks and internal scheduler structures are allocated statically or dynamically. For safety and predictability in real-time systems, many profiles prefer static allocation. If `configKERNEL_PROVIDED_STATIC_MEMORY` is used, the kernel (or scheduler) expects statically-allocated buffers to be provided by the application/profile and will use the static stack/TCB sizes you configured.

- Stack sizes and priorities (`configHRT_TASKS_STACK_SIZE`, `configSRT_TASKS_STACK_SIZE`, `configHRT_TASKS_PRIORITY`, `configSRT_TASKS_PRIORITY`): define the per-class resource limits and priority bands. HRT tasks should have enough stack and an appropriate priority to ensure they meet their deadlines. Note that this scheduler is timeline-driven and does not change the multilevel priority rules of FreeRTOS — priority choices should still respect your system's interrupt and task priority design.

- Debug flags (`INCLUDE_vPrintSubframes`, `INCLUDE_vPrintSubframesJson`): enable verbose timeline dumps. These are intended for test and debug profiles and should be disabled in production builds for performance and code-size reasons.

### Practical notes and best practices

- Static allocation is recommended for safety-critical HRT profiles to avoid heap fragmentation and unpredictable allocation latencies.
- Keep SRT tasks low priority and design them to be resumable because they may be preempted frequently by HRT slots.
- Use the printable timeline (`vPrintMajorSubframes()` or the JSON flag) during development to verify that timeline definitions and task placements match expectations.
- If you already have files in `profiles/` tracked by Git, `.gitignore` changes will not untrack them automatically.

## Example Configuration

```c
void PROFILE_setup(void)
{
    /* HRT tasks */
    xTaskHrtCreate(prvHrtControlTask, "HRT_Control", NULL, 0, 0, 3, NULL);
    xTaskHrtCreate(prvHrtActuatorTask, "HRT_Actuator", NULL, 0, 7, 10, NULL);
    
    /* SRT tasks */
    xTaskSrtCreate(prvSrtBackgroundTask, "SRT-background", NULL, 0, NULL);

    vPrintMajorSubframes();
}
```

### 📤 Example Output

```text
=== Subframe 0 ===
HRT count: 2
HRT[0]: HRT_Control | Start: 0 | End: 3
HRT[1]: HRT_Actuator | Start: 7 | End: 10
SRT count: 1
SRT[0]: SRT-background

[ 0 ] HRT_Control START
[ 2 ] HRT_Control END
[ 2 ] SRT-background START
[ 7 ] HRT_Actuator START
[ 8 ] HRT_Actuator END
[ 10 ] HRT_Control START
Deadline miss!
[ 13 ] SRT-background START
[ 17 ] HRT_Actuator START
Deadline miss!
[ 20 ] HRT_Control START
[ 22 ] HRT_Control END
[ 22 ] SRT-background START
[ 27 ] HRT_Actuator START
[ 27 ] HRT_Actuator END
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