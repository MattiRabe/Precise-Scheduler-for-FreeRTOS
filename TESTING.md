# Test Suite — Profiles Overview

This document describes every test profile (each folder in `testing/`) and the specific scheduling scenario it checks. The goal is to make explicit what each test is intended to validate about the timeline-driven scheduler (HRT/SRT): start/end behavior, deadline enforcement, preemption, restarts, SRT behaviour and stress cases.

## How to run a profile

- Build + run a profile:

```sh
make run PROFILE=TXX-name
```

- For verbose trace output + GANTT chart:

```sh
make trace PROFILE=TXX-name
```

- Useful check after start: look at the `vPrintMajorSubframes()` output printed at startup — it shows the major/subframe layout and task placements. Deadline misses are reported through the scheduler trace hooks.

## Legend

- HRT = Hard Real-Time task (has subframe, start, end). If it exceeds end, scheduler terminates it.
- SRT = Soft Real-Time task (executes in leftover/idle time inside subframe).
- The tests are named by directory; each `setup.c` in the directory builds the scenario and includes a short top comment describing intent.

## Profiles (one entry per folder)

### T00-idle
- Purpose: sanity / bootstrap test.
- Scenario: no tasks are created; verifies scheduler initialization with empty workload.
- What to verify: scheduler starts and `vPrintMajorSubframes()` prints the major/subframe layout (no tasks assigned).

### T01-hrt_single-4x10
- Purpose: minimal HRT case.
- Scenario: a small set of HRT tasks assigned to different subframes with non-overlapping start/end windows.
- What to verify: each HRT starts and ends at configured ticks; no unexpected deadline misses when work fits in the window.

### T02-hrt_deadline_miss-4x10
- Purpose: deadline-miss enforcement.
- Scenario: HRT tasks use the infinite-work simulator to force overruns and trigger deadline-miss handling.
- What to verify: scheduler detects deadline misses and forces termination of overrunning HRT tasks; trace shows calls to the deadline-miss hooks.

### T03-hrt_neighboring-4x10
- Purpose: boundary and handoff correctness.
- Scenario: HRT entries are arranged to test exact boundaries and contiguous windows across subframes (including multiple HRTs per subframe in some cases).
- What to verify: no overlaps across boundaries, correct handoff and restart semantics between adjacent subframes.

### T04-hrt_short-4x10
- Purpose: short-deadline verification.
- Scenario: HRT tasks with very short start/end intervals to stress deadline enforcement.
- What to verify: correct termination or completion depending on simulated work; ensure the scheduler flags deadline misses when execution cannot finish in the small window.

### T05-hrt_long-4x10
- Purpose: tasks occupying most of the subframe.
- Scenario: HRTs are sized to occupy (almost) the full subframe duration.
- What to verify: SRT tasks should get little or no CPU in those subframes; HRT scheduling remains consistent when windows are large.

### T06-hrt_packed-4x10
- Purpose: tightly-packed HRTs inside subframes.
- Scenario: multiple HRTs placed serially inside the same subframe to validate scheduling multiple HRTs back-to-back.
- What to verify: order preservation, no deadline violation when each HRT fits its allocated slot, and correct termination when overruns occur.

### T07-srt_only-4x10
- Purpose: SRT-only behavior.
- Scenario: only SRT tasks are created (no HRTs) to observe best-effort scheduling.
- What to verify: SRT tasks run according to SRT policy and the compile-time ordering; confirm SRT fairness across subframes.

### T08-srt_overflow-2x5
- Purpose: SRT capacity overflow.
- Scenario: many SRT tasks scheduled into a small subframe so there isn't time to run them all.
- What to verify: observe which SRTs execute and which are starved within the subframe; validate system remains stable under SRT overload.

### T09-srt_blocking-2x10
- Purpose: interaction of blocking/long HRTs with SRTs.
- Scenario: HRT tasks that occupy entire subframes (or run indefinitely) alongside SRTs to see SRT starvation and blocking.
- What to verify: SRTs should be preempted or prevented from running when HRTs monopolize the CPU; verify forced terminations for infinite HRTs.

### T10-mixed-2x10
- Purpose: mixed HRT + SRT scheduling within a moderate major frame.
- Scenario: Several HRTs and several SRTs spread across two subframes; SRTs run in leftover slots.
- What to verify: correct preemption of SRT by HRT, SRT execution in leftover windows, and correct HRT start/end behaviour.

### T11-mixed-1x20
- Purpose: single (20-tick) subframe mixed scenario.
- Scenario: HRTs and multiple SRTs configured inside a single subframe of 20 ticks.
- What to verify: HRTs take their windows and SRTs occupy leftover time; verify proper preemption and ordering inside the long minor frame.

### T12-mixed-1x40
- Purpose: single (40-tick) subframe mixed scenario.
- Scenario: longer subframe with several long and short HRT windows plus SRTs.
- What to verify: SRTs run in leftover time between HRTs; HRT deadline enforcement across a large minor frame.

### T13-mixed_stress-8x5
- Purpose: stress test with many short subframes.
- Scenario: loop-created HRTs and SRTs in each of many (8) small subframes to increase context switching and scheduling frequency.
- What to verify: scheduler stability and correctness under high-frequency HRT activations and many SRTs; check for state corruption and correct instance restarts.

### T14-mixed_stress-2x20
- Purpose: stress test with fewer but longer subframes.
- Scenario: multiple HRTs and SRTs in two long subframes to exercise longer-running HRTs mixed with several SRTs.
- What to verify: consistent deadline handling, SRT scheduling in leftover intervals and correct behaviour with larger subframe durations.

### T15-mixed_stress-1x40
- Purpose: single large subframe stress.
- Scenario: one huge subframe containing several HRTs spaced across the interval and multiple SRTs.
- What to verify: scheduler must correctly sequence long HRTs and interleave SRTs where time permits; check restart semantics across major-frame boundaries for tasks scheduled repeatedly.

## What to look for when you run a profile
- `vPrintMajorSubframes()` output — confirms your intended timeline and task placements.
- Task log prints like `[ <tick> ] <task-name> START/END` — verify start times and completion behaviour.
- Trace showing deadline misses (the scheduler calls `traceTASK_DEADLINE_MISS`) and the subsequent forced termination (`prvTerminateTask`) for HRT tasks that overrun.
- For restart tests: after a task is terminated at a deadline, verify the next scheduled instance restarts at its assigned window.
- For SRT tests: confirm SRT tasks only run when HRTs are not active; SRTs may be preempted mid-execution.

## Notes and tips
- Each profile’s `setup.c` file includes a top comment describing intent — read it to confirm what to expect before running a profile.
- If you add a new test, follow the naming conventions (Txx-description) and include a short comment at the top of `setup.c` stating the scenario/purpose.
- To reproduce an issue reliably, prefer using profiles with deterministic simulated workloads:
  - `prvHrtTaskSimulateWork()` uses deterministic busy-wait simulated work.
  - `prvHrtTaskSimulateInfiniteWork()` intentionally never finishes — useful to verify forced termination semantics.
