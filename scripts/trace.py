import json
import sys
import asyncio
import shutil

if len(sys.argv) >= 2:
    TARGET, DURATION = sys.argv[1], 20*25000

def create_trace_logger(process, cpu_ticks_limit):
    async def read_output_lines(process):
        # todo: get the tasks from scheduler start
        tasks = None
        timeslot = None
        cache = []
        async for line in process.stdout:
            line = line.decode().strip()

            if line.startswith("[TASKS]"):
                parts = line[8:].split(" ")
                timeslot = int(parts[0])
                tasks = json.loads(parts[1])

            elif line.startswith("[TRACE]"):
                print(line)
                parts = line[8:].split(" ")
                timing = int(parts[0])

                if parts[1].startswith("TASK"):
                    cache.append((timing, parts[1], parts[2]))

                if timing > cpu_ticks_limit:
                    process.terminate()
                    await process.wait()
                    return cache, tasks, timeslot
            else:
                print(line)


    return asyncio.create_task(read_output_lines(process))


def pick_gdb_executable() -> str:
    # If debian -> gdb-multiarch, on Arch -> gdb
    for exe in ("gdb-multiarch", "gdb"):
        if shutil.which(exe):
            return exe
    raise FileNotFoundError("Neither 'gdb-multiarch' nor 'gdb' found in PATH")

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


async def run_capture_processes(target, cpu_ticks_limit):
    qemu = await create_qemu_process(target)
    qemu_reader = create_trace_logger(qemu, cpu_ticks_limit)

    try:
        return await qemu_reader
    except:
        qemu.kill()


async def capture_traces():
    trace, tasks, timeslot = await run_capture_processes(TARGET, DURATION)


if __name__ == "__main__" and TARGET:
    asyncio.run(capture_traces())
