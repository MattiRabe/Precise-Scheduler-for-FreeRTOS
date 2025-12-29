import json
import sys
import asyncio
import shutil

if len(sys.argv) >= 2:
    TARGET, DURATION = sys.argv[1], 100*25000

def create_trace_logger(process, cpu_ticks_limit):
    async def read_output_lines(process):
        # todo: get the tasks from scheduler start
        tasks = None
        cache = []
        async for line in process.stdout:
            line = line.decode().strip()
            print(line)

            if line.startswith("[TASKS]"):
                tasks = json.loads(line[8:])

            if line.startswith("[TRACE]"):
                parts = line[8:].split(" ")
                timing = int(parts[0])

                if parts[1].startswith("TASK"):
                    cache.append((timing, parts[1], parts[2]))

                if timing > cpu_ticks_limit:
                    process.terminate()
                    await process.wait()
                    return tasks, cache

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
    tasks, trace = await run_capture_processes(TARGET, DURATION)

    # print(trace)

if __name__ == "__main__" and TARGET:
    asyncio.run(capture_traces())
