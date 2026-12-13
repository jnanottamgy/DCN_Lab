import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

data_dir, out = sys.argv[1], sys.argv[2]
SEG = 340.0  # TCP segment size used by tcp-variants-comparison (mtu 400 - 60)

def load(name):
    t, w = [], []
    with open(f"{data_dir}/{name}-cwnd.data") as f:
        for line in f:
            a, b = line.split()
            t.append(float(a)); w.append(float(b) / SEG)
    return t, w

TEXT, MUTED, GRID = "#191919", "#666666", "#e6e6e6"
S1, S2, S3 = "#257de0", "#f47230", "#00b894"
plt.rcParams.update({"font.family": "DejaVu Sans", "font.size": 9, "axes.edgecolor": "#bdbdbd",
                     "axes.labelcolor": TEXT, "xtick.color": MUTED, "ytick.color": MUTED})

fig, axes = plt.subplots(1, 2, figsize=(9.2, 3.2), dpi=220, sharey=False)
panels = [
    ("No packet errors (error_p = 0)", "e0.0", [("TcpNewReno", "NewReno", S1, "-"), ("TcpLinuxReno", "LinuxReno", S2, "--")]),
    ("1% packet errors (error_p = 0.01)", "e0.01", [("TcpNewReno", "NewReno", S1, "-"), ("TcpLinuxReno", "LinuxReno", S2, "--"), ("TcpWestwoodPlus", "Westwood+", S3, ":")]),
]
for idx, (ax, (title, suffix, series)) in enumerate(zip(axes, panels)):
    for key, label, color, ls in series:
        t, w = load(f"{key}_{suffix}")
        ax.plot(t, w, color=color, lw=1.4 if ls != ":" else 1.8, ls=ls, label=label, drawstyle="steps-post")
        if idx == 1:  # right panel: line ends sit well apart -> name them directly
            ax.annotate(label, xy=(t[-1], w[-1]), xytext=(4, 0), textcoords="offset points",
                        color=TEXT, fontsize=8, va="center")
    ax.set_title(title, fontsize=9.5, color=TEXT, loc="left", pad=6)
    ax.set_xlabel("Time (s)")
    ax.set_xlim(0, 118)
    ax.grid(axis="y", color=GRID, lw=0.8)
    ax.spines[["top", "right"]].set_visible(False)
    if idx == 0:  # left panel: ends overlap -> legend in the empty top-right corner
        ax.legend(frameon=False, fontsize=8, loc="upper right")
axes[0].set_ylabel("Congestion window (segments)")
fig.tight_layout()
fig.savefig(out, bbox_inches="tight")
print("saved", out)
