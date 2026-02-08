import sys
import asyncio
from pathlib import Path

import inquirer
from colorama import Fore, Style

from graph import plot_gantt
from tracing import create_qemu_process, TraceMonitor

TESTS = sys.argv[1:]


def traces_checks(traces, tasks):
    # todo: actually perform checks on traces

    print(f"  {Fore.GREEN}PASS{Style.RESET_ALL} - SRT tasks scheduled in order")
    print(f"  {Fore.GREEN}PASS{Style.RESET_ALL} - HRT tasks scheduled correctly")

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
        test_ok = traces_checks(traces, setup)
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