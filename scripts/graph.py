import asyncio
import matplotlib.pyplot as plt
from matplotlib.patches import Patch

from debug import capture_traces

def plot_gantt_diagram(log, splits=1): # ChatGPT generated
    events = [(name, time) for time, name in log]

    gantt_data = []
    for i in range(len(events) - 1):
        name, start = events[i]
        _, end = events[i + 1]
        gantt_data.append((name, start, end - start))

    t_min, t_max = events[0][1], events[-1][1]
    total_range = events[-1][1]

    slice_size = total_range / splits
    intervals = [(t_min + i * slice_size, t_min + (i + 1) * slice_size) for i in range(splits)]

    task_rows = {"Tasks": 0, "PendSV": 1, "SysTick": 2}
    real_tasks = {name for (name, _, _) in gantt_data if name not in ("SysTick", "PendSV", "PENDSVSET")}
    for name in real_tasks:
        task_rows[name] = 0

    task_colors = {name: plt.cm.tab20(i % 20) for i, name in enumerate(real_tasks)}

    fig, axes = plt.subplots(splits, 1, figsize=(14, 4*splits))  # increase height

    if splits == 1:
        axes = [axes]

    for ax, (rs, re) in zip(axes, intervals):
        for name, start, duration in gantt_data:
            if name == "PENDSVSET":
                continue
            end = start + duration
            if end < rs or start > re:
                continue
            clipped_start = max(start, rs)
            clipped_end = min(end, re)
            row = task_rows.get(name, 0)
            color = task_colors.get(name, "lightgray")
            ax.barh(row, clipped_end - clipped_start, left=clipped_start, color=color, edgecolor="black", height=0.8)

        for name, start, _ in gantt_data:
            if rs <= start <= re:
                if name == "PENDSVSET":
                    ax.plot([start, start], [-0.5, 2.5], color="gray", linestyle="dotted")
                if name == "SysTick":
                    ax.plot([start, start], [-0.5, 2.5], color="black")

        ax.set_xlim(rs, re)
        ax.xaxis.get_major_formatter().set_scientific(False)
        ax.set_title(f"{int(rs)} → {int(re)} ticks")

    axes[0].set_yticks([0, 1, 2])
    axes[0].set_yticklabels(["Tasks", "PendSV", "SysTick"])

    legend_handles = [Patch(facecolor=c, edgecolor="black", label=n) for n, c in sorted(task_colors.items())]
    axes[0].legend(handles=legend_handles, loc='upper left', bbox_to_anchor=(1.05, 1), borderaxespad=0.)

    plt.subplots_adjust(left=0.08, right=0.85, top=0.95, bottom=0.05, hspace=0.6)
    plt.show()

if __name__ == "__main__":
    plot_gantt_diagram(asyncio.run(capture_traces()), splits=4)