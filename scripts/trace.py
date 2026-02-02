import json
import sys
import asyncio

from graph import plot_gantt

if len(sys.argv) >= 2:
    TARGET, MAJORS = sys.argv[1], 8

def create_trace_logger(process, majors_limit, printing):
    async def read_output_lines(process):
        cpu_tick_limit = 0
        subframes = None
        timeslot = None
        cache = []
        async for line in process.stdout:
            line = line.decode().strip()

            if line.startswith("[TASKS]"):
                parts = line[8:].split(" ")
                timeslot = int(parts[0])
                subframes = json.loads(parts[1])
                
                major = timeslot*len(subframes)
                cpu_tick_limit = 25000*major*majors_limit

            elif line.startswith("[TRACE]"):
                parts = line[8:].split(" ")
                timing = int(parts[0])
                ended = parts[1].endswith("END")

                if parts[1].startswith("TASK"):
                    cache.append((timing, parts[2], ended))

                if parts[1].startswith("SysTick"):
                    cache.append((timing, "SysTick", ended))
                
                if timing >= cpu_tick_limit:
                    process.terminate()
                    await process.wait()
                    
                    trace = compute_end_times(cache)
                    return trace, subframes, timeslot
            elif printing:
                print(line)

    return asyncio.create_task(read_output_lines(process))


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


def compute_end_times(data):
    gantt_data = []
    active_index = {}
    for time, name, ended in data:
        if ended:
            index = active_index.pop(name, None)
            if index is not None:
                start, index_name = gantt_data[index]
                assert index_name == name
                gantt_data[index] = (start, name, time)
        else:
            active_index[name] = len(gantt_data)
            gantt_data.append((time, name))

    last_time = data[-1][0]

    return [x if len(x) == 3 else (*x, last_time) for x in gantt_data]

async def run_capture_processes(target, major_cycles_limit, printing=False):
    qemu = await create_qemu_process(target)
    qemu_reader = create_trace_logger(qemu, major_cycles_limit, printing)

    try:
        return await qemu_reader
    except:
        qemu.kill()

async def plot_gantt_traces():
    trace, _, _ = await run_capture_processes(TARGET, MAJORS, True)

    plot_gantt(trace, splits=MAJORS)


if __name__ == "__main__" and TARGET:
    asyncio.run(plot_gantt_traces())
