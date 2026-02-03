# Test Suite — Profiles Overview

This document describes every test profile (each folder in `profiles/`) and the specific scheduling scenario it checks. The goal is to make explicit what each test is intended to validate about the timeline-driven scheduler (HRT/SRT): start/end behavior, deadline enforcement, preemption, restarts, and stress cases.

## How to run a profile

- Build + run a profile:

```sh
make all
make run PROFILE=TXX-name
```

- For verbose trace output:

```sh
make trace PROFILE=TXX-name
```

- Useful check after start: look at the `vPrintMajorSubframes()` output printed at startup — it shows the major/subframe layout and task placements. Deadline misses are reported through the scheduler trace hooks.

## Legend

- HRT = Hard Real-Time task (has subframe, start, end). If it exceeds end, scheduler terminates it.
- SRT = Soft Real-Time task (executes in leftover/idle time inside subframe).
- The tests are named by directory; each `setup.c` in the directory builds the scenario.

## Profiles (one entry per folder)

### T00-idle
- Purpose: sanity / bootstrap test.
- Scenario: No tasks created. Ensures the scheduler initializes and the major/subframe printing path works even when no HRT/SRT exist.
- What to verify: scheduler starts, `vPrintMajorSubframes()` prints an empty timeline.

### T01-hrt_single-4x10
- Purpose: minimal HRT behavior.
- Scenario: two HRT tasks placed in different subframes with non-overlapping start/end ranges (simple start/end correctness).
- What to verify: each HRT starts at its configured start tick and ends (normal completion) before its deadline if its simulated work finishes within the window. No premature termination nor false deadline misses.

### T02-hrt_at_edges-4x10
- Purpose: boundary/start/end behavior.
- Scenario: HRT tasks that start exactly at tick 0 and tasks that finish exactly at their deadline boundary.
- What to verify: scheduler correctly activates tasks at subframe boundaries (tick 0) and correctly terminates tasks that finish exactly at deadline (no off-by-one errors).

### T03-hrt_neighboring-4x10
- Purpose: neighbor subframe handoff / restart correctness.
- Scenario: two HRT tasks scheduled in adjacent subframes with contiguous time ranges.
- What to verify: no overlap, correct handoff between subframes and restart behavior for repeated major frames.

### T04-hrt_strict_deadline-4x10
- Purpose: strict/short deadlines.
- Scenario: several HRT tasks with very short execution windows (small start/end intervals).
- What to verify: scheduler enforces strict deadlines; verify correct termination and trace of deadline misses when load exceeds short windows.

### T05-hrt_loose_deadline-4x10
- Purpose: HRT occupying full subframe.
- Scenario: HRT tasks that occupy the whole subframe duration.
- What to verify: SRT should get no CPU in those subframes; HRT scheduling remains correct when HRT covers entire subframe.

### T06-hrt_restart_same-4x10
- Purpose: validate restart semantics for identical HRT entries.
- Scenario: the same task (same name/function) scheduled in the same slot across different subframes (i.e., same task conceptually restarted in next subframe).
- What to verify: each HRT instance is independent and restarted correctly at its next assigned slot (no leftover state from previous instance).

### T07-hrt_general-4x10
- Purpose: general multi-HRT scenario.
- Scenario: several HRT tasks across subframes with differing start/end windows (a normal mixed HRT distribution).
- What to verify: general scheduling correctness across mid-size set of HRT tasks (start ordering, no overlaps, proper completion/termination).

### T08-hrt_packed-4x10
- Purpose: tightly-packed HRTs inside a subframe.
- Scenario: multiple HRT tasks placed one after another inside the same subframe (packed schedule).
- What to verify: scheduler can schedule multiple HRTs serially within the same subframe, maintaining order and honoring each HRT’s deadline.

### T09-srt_only-4x10
- Purpose: SRT-only behavior (no HRT).
- Scenario: no HRT tasks; only SRTs created.
- What to verify: SRT tasks run in *best-effort* mode — they should be scheduled by the system when there are no HRT tasks; behaviour consistent across frames.

### T10-srt_confined_to_idle-4x10
- Purpose: verify SRT runs only in idle (outside HRT) time.
- Scenario: one short HRT in each subframe plus several SRTs.
- What to verify: SRT tasks do not run while HRT is active; SRT tasks execute in the leftover time within the subframe and can be preempted by HRT activation.

### T11-mixed_schedule-4x10
- Purpose: mixed HRT + SRT interplay.
- Scenario: HRT tasks in different subframes and SRT tasks in both subframes.
- What to verify: interplay and preemption — SRT tasks run when HRT is not active; HRT preempts SRT; ordering and fairness of SRT across major frames.

### T12-single_subframe_restart-1x40
- Purpose: restart semantics inside single (long) subframe.
- Scenario: a single subframe (major frame length large) where the same HRT task name is scheduled twice sequentially (first half and second half).
- What to verify: HRT is restarted correctly at the deadline boundary within the same major-frame structure (reset of HRT instance, correct reinitialization).

### T13-single_subframe-1x80
- Purpose: long HRTs within a single subframe.
- Scenario: two long HRT tasks each spanning half the subframe in a single-subframe major cycle.
- What to verify: long-running HRT scheduling and deadline enforcement across a large subframe.

### T14-single_subframe_mixed-1x80
- Purpose: mixed HRT + SRT inside long subframe.
- Scenario: long HRTs plus SRT tasks in the same (single) subframe.
- What to verify: SRT tasks receive CPU only in HRT leftover time (if any) and are preempted correctly by HRT activations in a large subframe.

### T15-long_subframe_few-2x20
- Purpose: few but long subframes (long-duration HRTs).
- Scenario: two long subframes, one HRT in each that has long duration.
- What to verify: scheduler’s ability to handle long-duration HRT tasks and subframe boundary behavior.

### T16-long_subframes-4x20
- Purpose: deadline handling with longer minor frames.
- Scenario: longer subframe durations (20 tick minor frames) with HRTs assigned.
- What to verify: consistent deadline enforcement and correct timing with larger subframe durations.

### T17-short_subframe_many-8x5
- Purpose: stress the scheduler with many small subframes and many HRTs.
- Scenario: 8 subframes, creating an HRT task in almost every minor frame (loop creates 8 HRTs).
- What to verify: overhead and correctness under high-frequency switching; scheduler’s ability to activate/terminate many HRTs rapidly without state corruption.

### T18-more_subframes-8x10
- Purpose: larger major cycle with non-overlapping HRTs.
- Scenario: double number of subframes compared to baseline; HRTs in non-adjacent subframes.
- What to verify: correct handling of larger major cycles, subframe indexing, and non-overlapping HRT placement.

### custom
- Purpose: example/demo profile with a realistic mix of HRT and SRT tasks.
- Scenario: multiple HRT tasks across several subframes, some SRT tasks, also includes statically created HRT (demonstrates both dynamic and static creation).
- What to verify: representative system behavior — good for manual checks, demo prints and trace examination; often used as the default profile for demonstrations.

### srt-profile
- Purpose: SRT-focused test with a small HRT seed.
- Scenario: mostly SRT tasks across subframes with a single HRT in one subframe.
- What to verify: SRT scheduling under near-only-SRT load, plus how SRT reacts to an intermittent HRT activation; also used to exercise the SRT workload generator and parameters.

## What to look for when you run a profile
- `vPrintMajorSubframes()` output — confirms your intended timeline and task placements.
- Task log prints like `[ <tick> ] <task-name> START/END` — verify start times and completion behaviour.
- Trace showing deadline misses (the scheduler calls `traceTASK_DEADLINE_MISS`) and the subsequent forced termination (`prvTerminateTask`) for HRT tasks that overrun.
- For restart tests: after a task is terminated at a deadline, verify the next scheduled instance restarts at its assigned window.
- For SRT tests: confirm SRT tasks only run when HRTs are not active; SRTs may be preempted mid-execution.

## Notes and tips
- Each profile’s `setup.c` fully documents the intended scenario (see the top comment in the file). Use those comments to confirm intended behavior before running a test.
- If you add a new test, follow the naming conventions and include a short comment at the top of `setup.c` stating the scenario/purpose.
- To reproduce an issue reliably, prefer using profiles with deterministic simulated workloads:
  - `prvHrtTaskSimulateWork()` uses deterministic busy-wait simulated work.
  - `prvHrtTaskSimulateInfiniteWork()` intentionally never finishes — useful to verify forced termination semantics.
