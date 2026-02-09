import sys
import asyncio
from pathlib import Path

import inquirer
from colorama import Fore, Style

from graph import plot_gantt
from tracing import create_qemu_process, TraceMonitor

TESTS = sys.argv[1:]
TICKS_PER_MS = 25000

def _overlaps(a_start, a_end, b_start, b_end):
    return a_start < b_end and a_end > b_start

def check_hrt_runs_once_per_subframe(traces, task_subframes, subframe_duration_ms, major_limit):
    sf_ticks = TICKS_PER_MS * subframe_duration_ms
    major_ticks = sf_ticks * len(task_subframes)

    # Expected HRT names per subframe
    expected_hrt = []
    for sub in task_subframes:
        expected_hrt.append([name for name, _, _ in sub.get("HRT", [])])

    # Collect occurrences per (major, subframe, task):
    # - real_slices: list of (s,e) with s < e
    # - markers: list of s where s == e so deadline miss because no end to that HRT task
    real_slices = {}
    markers = {}

    for s, name, e in traces:
        major_idx = s // major_ticks
        if major_idx >= major_limit:
            continue

        sf = (s % major_ticks) // sf_ticks

        if name not in expected_hrt[sf]:
            continue

        key = (major_idx, sf, name)

        if s < e:
            real_slices.setdefault(key, []).append((s, e))
        else:
            # s == e (MISS/COMPLETE marker or unclosed start)
            markers.setdefault(key, []).append(s)

    # For each expected (major, subframe, hrt), decide the count:
    # prefer real slices; otherwise fall back to markers.
    for major_idx in range(major_limit):
        for sf, names in enumerate(expected_hrt):
            for hrt_name in names:
                key = (major_idx, sf, hrt_name)

                if key in real_slices:
                    count = len(real_slices[key])
                else:
                    count = len(markers.get(key, []))

                if count != 1:
                    print(
                        f"    HRT '{hrt_name}' start count in major {major_idx}, subframe {sf}: "
                        f"{count} (expected 1)"
                    )
                    return False
    print(f"  {Fore.GREEN}PASS{Style.RESET_ALL} - HRT run once per subframe")
    return True

def check_srt_order_and_subframe(traces, task_subframes, subframe_duration_ms, major_limit):
    sf_ticks = TICKS_PER_MS * subframe_duration_ms
    major_ticks = sf_ticks * len(task_subframes)

    expected = [sub.get("SRT", []) for sub in task_subframes]
    expected_all = {name for srt_list in expected for name in srt_list}

    # first_start[(major_idx, sf)][task] = first start tick (ignore preemption)
    first_start = {}

    for s, name, e in traces:
        # Ignore marker-only events (MISS/COMPLETE recorded as (t, name, t))
        # For SRT ordering we care about actual "start slices"; markers would add noise.
        if s == e:
            continue

        # Ignore tasks not configured as SRT anywhere
        if name not in expected_all:
            continue

        major_idx = s // major_ticks
        if major_idx >= major_limit:
            continue

        sf = (s % major_ticks) // sf_ticks

        # SRT must not start in a subframe where it's not configured
        if name not in expected[sf]:
            print(f"    SRT '{name}' started in wrong subframe {sf} (major {major_idx})")
            return False

        key = (major_idx, sf)
        bucket = first_start.setdefault(key, {})

        # Keep only the first start for this SRT in this (major, subframe)
        if name not in bucket:
            bucket[name] = s

    # Verify order for each captured (major, subframe); partial execution is allowed
    for major_idx in range(major_limit):
        for sf, expected_list in enumerate(expected):
            if not expected_list:
                continue

            bucket = first_start.get((major_idx, sf), {})
            if not bucket:
                continue  # no SRT started here -> ok (partial execution allowed)

            got = sorted(bucket, key=bucket.get)

            # Check relative order: indices must be increasing in expected_list
            pos = {name: i for i, name in enumerate(expected_list)}
            indices = [pos[n] for n in got]

            if any(indices[i] >= indices[i + 1] for i in range(len(indices) - 1)):
                print(f"    SRT order violation in major {major_idx}, subframe {sf}")
                print(f"      expected: {expected_list}")
                print(f"      got:      {got}")
                return False

    return True



def traces_checks(traces, tasks, duration, major_limit):
    if not check_hrt_runs_once_per_subframe(traces, tasks, duration, major_limit):
        print(f"  {Fore.RED}FAIL{Style.RESET_ALL} - HRT check failed")
        return False

    if not check_srt_order_and_subframe(traces, tasks, duration, major_limit):
        print(f"  {Fore.RED}FAIL{Style.RESET_ALL} - SRT check failed")
        return False

    return True


async def run_test_process(target):
    monitor = TraceMonitor(await create_qemu_process(target))
    assert_ok = True
    major_limit = 2

    def parse_test_asserts(line):
        nonlocal assert_ok
        nonlocal major_limit
        if line.startswith("[PASS]"):
            print(f"  {Fore.GREEN}PASS{Style.RESET_ALL} - {line[7:]}")
            major_limit = 0
        if line.startswith("[FAIL]"):
            print(f"  {Fore.RED}FAIL{Style.RESET_ALL} - {line[7:]}")
            assert_ok = False
            raise InterruptedError

    monitor.parse_extra = parse_test_asserts
    traces = await monitor.execute_capture(major_limit=major_limit)
    setup = monitor.task_subframes
    duration = monitor.subframe_duration
    
    if major_limit > 0 and assert_ok:
        test_ok = traces_checks(traces, setup, duration, major_limit)
    else:
        test_ok = assert_ok

    print()

    if not test_ok:
        question = inquirer.Confirm('proceed', message="Do you want to show trace graph?")
        confirm = inquirer.prompt([question])["proceed"]

        if confirm:
            cpu_ticks = 25000 * duration * len(setup) # extend unfinished graph
            plot_gantt(traces, fix_t_max=cpu_ticks, splits=(2 * len(setup)))

    return test_ok


async def main():
    print(f"{Fore.BLUE}{'-'*44}")
    print(f"{Fore.BLUE}| {Style.BRIGHT}Started realtime scheduler testing suite {Style.NORMAL}|")
    print(f"{Fore.BLUE}{'-'*44}{Style.RESET_ALL}")

    for target in TESTS:
        full_name = Path(target).parent.name
        id, test_name, timing = full_name.split("-")

        print(f"{Fore.WHITE}[{id[1:]}] Running {Style.BRIGHT}\"{test_name}\"{Style.NORMAL} ({timing})")
        test_ok = await run_test_process(target)

        if not test_ok:
            break
    
    if test_ok:
        print(f"Successfully ran {len(TESTS)} test cases.")
    else:
        print(f"Stopped at failing test.")
    

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass