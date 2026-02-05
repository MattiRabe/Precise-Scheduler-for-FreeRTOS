import sys
import asyncio
from enum import Enum

class Task(Enum):
    END = "pause" 
    START = "start"
    COMPLETE = "complete"
    MISS = "terminate (deadline miss)"

PRINTING = "--print" in sys.argv

if len(sys.argv) >= 2:
    TARGET, MAJORS = sys.argv[1], 8

printing = True
last_event = None

def print_task_line(timing, task, event):
    global last_event
    if not last_event in (Task.MISS, Task.COMPLETE):
        print(f"[{timing/25000:10.3f} ms ] {task} {event.value}")

    last_event = event

async def read_output_lines(process):
    global printing
    async for line in process.stdout:
        line = line.decode().strip()

        if line.startswith("[TRACE]"):
            parts = line[8:].split(" ")
            timing = int(parts[0])
            ended = parts[1].endswith("END")

            if parts[1].startswith("COMPLETE"):
                print_task_line(timing, parts[2], Task.COMPLETE)

            if parts[1].startswith("MISS"):
                print_task_line(timing, parts[2], Task.MISS)

            if parts[1].startswith("TASK"):
                event = Task.END if ended else Task.START
                print_task_line(timing, parts[2], event)

        elif line.startswith("[TASKS]"):
            printing = PRINTING
        elif printing:
            print(line)

async def create_qemu_process(target):
    return await asyncio.create_subprocess_exec(
        "qemu-system-arm",
        "-M", "mps2-an385",
        "-icount", "shift=0,align=on",
        "-nographic",
        "-kernel", target,
        stdin=asyncio.subprocess.DEVNULL,
        stdout=asyncio.subprocess.PIPE,
        stderr=asyncio.subprocess.STDOUT)

async def main():
    qemu = await create_qemu_process(TARGET)
    try:
        await read_output_lines(qemu)
    finally:
        if qemu.returncode is None:
            qemu.terminate()
            await qemu.wait()

if __name__ == "__main__" and TARGET:
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
