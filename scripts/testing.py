import sys
import asyncio
from trace import run_capture_processes

TESTS = sys.argv[1:]

async def main():
    for test in TESTS:
        print(f"Running test: {test}")

        traces, setup, duration = await run_capture_processes(test, 1)
        print(f"Subframe duration: {duration}")
        print(f"Setup: {setup}")
        print(f"Traces: {traces}")

if __name__ == "__main__":
    asyncio.run(main())
