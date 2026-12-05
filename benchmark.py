#!/usr/bin/env python3
"""Benchmark the Rust, Goose, Odin, C and Zig solutions of a day (release builds, -O3).

usage: python3 benchmark.py [DAY] [-n RUNS] [-w WARMUP] [--scale N] [--readme]
"""
import argparse
import os
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BUILD = ROOT / ".bench"
TTY = sys.stdout.isatty() and not os.environ.get("NO_COLOR")


def c(code, s):
    return f"\033[{code}m{s}\033[0m" if TTY else str(s)


bold = lambda s: c("1", s)
dim = lambda s: c("2", s)
green = lambda s: c("32", s)
red = lambda s: c("31", s)
cyan = lambda s: c("36", s)
yellow = lambda s: c("33", s)
COLORS = {"rust": lambda s: c("38;5;208", s), "goose": lambda s: c("38;5;141", s),
          "odin": lambda s: c("38;5;39", s), "c": lambda s: c("38;5;69", s),
          "zig": lambda s: c("38;5;214", s)}


def visible_len(s):
    return len(re.sub(r"\033\[[0-9;]*m", "", s))


def pad(s, w, right=False):
    gap = " " * max(0, w - visible_len(s))
    return gap + s if right else s + gap


def fmt_time(ns):
    for unit, div in (("s", 1e9), ("ms", 1e6), ("µs", 1e3)):
        if ns >= div:
            return f"{ns / div:.2f} {unit}"
    return f"{ns:.0f} ns"


def fmt_bytes(b):
    for unit in ("GiB", "MiB", "KiB"):
        div = {"GiB": 1 << 30, "MiB": 1 << 20, "KiB": 1 << 10}[unit]
        if b >= div:
            return f"{b / div:.2f} {unit}"
    return f"{b:.0f} B"


def step(msg):
    print(f"{cyan('▸')} {msg}", flush=True)


def build(day):
    BUILD.mkdir(exist_ok=True)
    cmds = {
        "rust": ["rustc", "--edition", "2021", "-C", "opt-level=3", "-C", "debuginfo=0",
                 "-C", "debug-assertions=off", "-C", "overflow-checks=off",
                 "-o", str(BUILD / f"day{day}-rust"), f"{day}/main.rs"],
        "goose": ["goose", "build", f"{day}/main.goose", "-O3", "--cc", "clang",
                  "-o", str(BUILD / f"day{day}-goose")],
        "odin": ["odin", "build", f"{day}/main.odin", "-file", "-o:speed",
                 f"-out:{BUILD / f'day{day}-odin'}"],
        "c": ["clang", "-std=c11", "-O3", f"{day}/main.c", "-o", str(BUILD / f"day{day}-c")],
        "zig": ["zig", "build-exe", "-OReleaseFast", "-fstrip", "-fsingle-threaded", "--dep", "lib",
                f"-Mroot={day}/main.zig", "-OReleaseFast", "-fstrip", "-fsingle-threaded", "-Mlib=lib/lib.zig",
                f"-femit-bin={BUILD / f'day{day}-zig'}"],
    }
    srcs = {"rust": "rs", "goose": "goose", "odin": "odin", "c": "c", "zig": "zig"}
    cmds = {n: cmd for n, cmd in cmds.items() if (ROOT / day / f"main.{srcs[n]}").exists()}
    if not cmds:
        sys.exit(red(f"no solutions found in {day}/ (main.rs, main.goose, main.odin, main.c, main.zig)"))
    missing = [n for n in srcs if n not in cmds]
    if missing:
        step(dim(f"skipping {', '.join(missing)} (no {day}/main.* file)"))
    tools = {"rust": ["rustc"], "goose": ["goose", "clang"], "odin": ["odin"], "c": ["clang"], "zig": ["zig"]}
    for name in cmds:
        for tool in tools[name]:
            if not shutil.which(tool):
                sys.exit(red(f"missing tool: {tool}"))
    for name, cmd in cmds.items():
        step(f"building {COLORS[name](name)} {dim(' '.join(cmd))}")
        r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            sys.exit(red(f"build failed for {name}:\n{r.stdout}{r.stderr}"))
    return {name: BUILD / f"day{day}-{name}" for name in cmds}


def run_once(exe, devnull):
    """Spawn exe in the cwd, return (wall_ns, user_s, sys_s, peak_rss_bytes, exit_code)."""
    t0 = time.perf_counter_ns()
    pid = os.posix_spawn(str(exe), [str(exe)], os.environ,
                         file_actions=[(os.POSIX_SPAWN_DUP2, devnull, 1),
                                       (os.POSIX_SPAWN_DUP2, devnull, 2)])
    _, status, ru = os.wait4(pid, 0)
    wall = time.perf_counter_ns() - t0
    rss = ru.ru_maxrss if sys.platform == "darwin" else ru.ru_maxrss * 1024
    return wall, ru.ru_utime, ru.ru_stime, rss, os.waitstatus_to_exitcode(status)


def bench(exes, runs, warmup, workdir):
    os.chdir(workdir)
    devnull = os.open(os.devnull, os.O_WRONLY)
    results = {}
    for name, exe in exes.items():
        for _ in range(warmup):
            run_once(exe, devnull)
        samples = []
        for i in range(runs):
            samples.append(run_once(exe, devnull))
            if not TTY and i + 1 < runs:
                continue
            done = int(30 * (i + 1) / runs)
            print(f"\r  {pad(COLORS[name](name), 6)} {COLORS[name]('█' * done)}{dim('░' * (30 - done))} "
                  f"{i + 1:>4}/{runs}", end="", flush=True)
        print()
        codes = {s[4] for s in samples}
        if codes != {0}:
            sys.exit(red(f"✗ {name} exited with codes {sorted(codes)} during benchmark, aborting"))
        results[name] = samples
    os.close(devnull)
    return results


def stats(samples):
    wall = sorted(s[0] for s in samples)
    rss = [s[3] for s in samples]
    return {
        "mean": statistics.fmean(wall),
        "median": statistics.median(wall),
        "stdev": statistics.stdev(wall) if len(wall) > 1 else 0.0,
        "min": wall[0],
        "max": wall[-1],
        "p95": wall[min(len(wall) - 1, int(len(wall) * 0.95))],
        "user": statistics.fmean(s[1] for s in samples) * 1e9,
        "sys": statistics.fmean(s[2] for s in samples) * 1e9,
        "rss_peak": max(rss),
        "rss_mean": statistics.fmean(rss),
    }


def box(title, rows, widths):
    total = sum(widths) + 3 * (len(widths) - 1) + 4
    top = f"╭─ {bold(title)} " + "─" * (total - visible_len(title) - 5) + "╮"
    print(top)
    for i, row in enumerate(rows):
        if row is None:
            print("├" + "─" * (total - 2) + "┤")
            continue
        cells = [pad(cell, w, right=j > 0) for j, (cell, w) in enumerate(zip(row, widths))]
        print("│ " + dim(" │ ").join(cells) + " │")
    print("╰" + "─" * (total - 2) + "╯")


def report(day, runs, warmup, exes, results, scale, scale_2d=False):
    st = {n: stats(s) for n, s in results.items()}
    names = list(st)
    scale_label = f"{scale}×{scale}" if scale_2d else f"{scale}×"
    print()
    print(bold(f"  Day {day}") + (bold(yellow(f"  {scale_label} input")) if scale > 1 else "") + dim(f"  ·  {runs} runs, {warmup} warmup  ·  " + flags(results, "  ·  ")))
    print()

    def better(metric, n, lower=True):
        vals = [st[k][metric] for k in names]
        best = min(vals) if lower else max(vals)
        return st[n][metric] == best

    def cell(metric, n, fmt):
        s = fmt(st[n][metric])
        return green(s) if better(metric, n) else s

    widths = [14] + [14] * len(names)
    header = [bold("metric")] + [bold(COLORS[n](n)) for n in names]
    rows = [header, None]
    for label, metric in (("mean", "mean"), ("median", "median"), ("± stdev", "stdev"),
                          ("min", "min"), ("p95", "p95"), ("max", "max")):
        rows.append([label] + [cell(metric, n, fmt_time) for n in names])
    rows.append(None)
    rows.append(["user cpu"] + [cell("user", n, fmt_time) for n in names])
    rows.append(["sys cpu"] + [cell("sys", n, fmt_time) for n in names])
    rows.append(["runs / sec"] + [green(f"{1e9 / st[n]['mean']:.1f}") if better("mean", n)
                                  else f"{1e9 / st[n]['mean']:.1f}" for n in names])
    rows.append(None)
    rows.append(["peak rss"] + [cell("rss_peak", n, fmt_bytes) for n in names])
    rows.append(["mean rss"] + [cell("rss_mean", n, fmt_bytes) for n in names])
    sizes = {n: exes[n].stat().st_size for n in names}
    rows.append(["binary size"] + [green(fmt_bytes(sizes[n])) if sizes[n] == min(sizes.values())
                                   else fmt_bytes(sizes[n]) for n in names])
    box("results", rows, widths)

    # bar charts
    print()
    for title, metric, fmt in (("mean wall time", "mean", fmt_time), ("peak memory", "rss_peak", fmt_bytes)):
        top = max(st[n][metric] for n in names)
        print(f"  {bold(title)}")
        for n in names:
            w = int(40 * st[n][metric] / top) if top else 0
            print(f"  {pad(COLORS[n](n), 6)} {COLORS[n]('█' * max(w, 1))} {dim(fmt(st[n][metric]))}")
        print()

    # verdict
    def ranking(metric):
        order = sorted(names, key=lambda n: st[n][metric])
        best = st[order[0]][metric]
        vs = ", ".join(f"{COLORS[n](n)} {bold(f'{st[n][metric] / best:.2f}×')}" for n in order[1:])
        return order[0], vs

    if len(names) < 2:
        return st, sizes
    best, vs = ranking("mean")
    print(f"  {bold('⚡')} {COLORS[best](bold(best))} is fastest  {dim('·')}  slower by: {vs}")
    best, vs = ranking("rss_peak")
    print(f"  {bold('🧠')} {COLORS[best](bold(best))} uses least peak memory  {dim('·')}  more by: {vs}")
    print()
    return st, sizes


HEX = {"rust": "#ff8700", "goose": "#af87ff", "odin": "#00afff", "c": "#5f87ff", "zig": "#f7a41d"}
FLAGS = {"rust": "rustc -C opt-level=3", "goose": "goose -O3 --cc clang",
         "odin": "odin -o:speed", "c": "clang -O3", "zig": "zig -OReleaseFast -fsingle-threaded"}


def flags(names, sep=" · "):
    return sep.join(FLAGS[n] for n in names)


def esc(s):
    return str(s).replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def render_svg(title, runs, warmup, st, sizes):
    """Terminal-style SVG: one bar chart per metric, best value in green."""
    names = list(st)
    metrics = [
        ("mean wall time", {n: st[n]["mean"] for n in names}, fmt_time,
         {n: f"± {fmt_time(st[n]['stdev'])}" for n in names}),
        ("peak memory", {n: st[n]["rss_peak"] for n in names}, fmt_bytes, {}),
    ]
    W, pad_x, label_w, bar_w, row_h = 760, 28, 70, 420, 26
    font = "ui-monospace, SFMono-Regular, Menlo, Consolas, monospace"
    out, y = [], 0

    def text(x, y, s, fill="#c9d1d9", size=13, weight="normal", anchor="start"):
        out.append(f'<text x="{x}" y="{y}" fill="{fill}" font-size="{size}" font-weight="{weight}" '
                   f'text-anchor="{anchor}">{esc(s)}</text>')

    y += 38
    text(pad_x, y, title, fill="#ffffff", size=18, weight="bold")
    y += 22
    text(pad_x, y, f"{runs} runs · {warmup} warmup · {flags(names)}", fill="#8b949e", size=11)
    for name, vals, fmt, extra in metrics:
        y += 36
        text(pad_x, y, name, fill="#ffffff", size=14, weight="bold")
        top, best = max(vals.values()), min(vals.values())
        y += 10
        for n in names:
            y += row_h
            w = max(2, bar_w * vals[n] / top) if top else 2
            text(pad_x, y, n, fill=HEX[n], weight="bold")
            out.append(f'<rect x="{pad_x + label_w}" y="{y - 14}" width="{bar_w}" height="18" rx="4" fill="#21262d"/>')
            out.append(f'<rect x="{pad_x + label_w}" y="{y - 14}" width="{w:.1f}" height="18" rx="4" fill="{HEX[n]}"/>')
            vx = pad_x + label_w + bar_w + 12
            win = vals[n] == best
            text(vx, y, fmt(vals[n]) + (" ★" if win else ""), fill="#3fb950" if win else "#c9d1d9",
                 weight="bold" if win else "normal")
            if n in extra:
                text(W - pad_x, y, extra[n], fill="#8b949e", size=11, anchor="end")
    y += 30
    for label, metric in (("fastest", "mean"), ("least memory", "rss_peak")) if len(names) > 1 else ():
        order = sorted(names, key=lambda n: st[n][metric])
        rest = "  ".join(f"{n} {st[n][metric] / st[order[0]][metric]:.2f}×" for n in order[1:])
        y += 22
        out.append(f'<text x="{pad_x}" y="{y}" font-size="13" fill="#c9d1d9" xml:space="preserve">{esc(label)}: '
                   f'<tspan fill="{HEX[order[0]]}" font-weight="bold">{esc(order[0])}</tspan>'
                   f'<tspan fill="#8b949e">  ·  {esc(rest)}</tspan></text>')
    H = y + 28
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" '
            f'font-family="{font}">\n'
            f'<rect width="{W}" height="{H}" rx="12" fill="#0d1117" stroke="#30363d"/>\n'
            + "\n".join(out) + "\n</svg>\n")


def parse_time(s):
    s = s.replace("★", "").strip()
    num, unit = s.split()
    mult = {"s": 1e9, "ms": 1e6, "µs": 1e3, "ns": 1.0}[unit]
    return float(num) * mult


def parse_bytes(s):
    s = s.replace("★", "").strip()
    num, unit = s.split()
    mult = {"GiB": 1 << 30, "MiB": 1 << 20, "KiB": 1 << 10, "B": 1}[unit]
    return float(num) * mult


def parse_day_svg(path):
    """Extract {lang: {'mean': ns, 'rss_peak': bytes}} from a generated day SVG."""
    texts = re.findall(r"<text\b[^>]*>(.*?)</text>", path.read_text())
    section = None
    cur_lang = None
    data = {}
    for t in texts:
        t = t.strip()
        if t in ("mean wall time", "peak memory"):
            section = "mean" if t == "mean wall time" else "rss_peak"
            cur_lang = None
        elif section and t in HEX:
            cur_lang = t
        elif section and cur_lang:
            val = parse_time(t) if section == "mean" else parse_bytes(t)
            data.setdefault(cur_lang, {})[section] = val
            cur_lang = None
    return data


def format_day_range(days):
    days = sorted(set(days))
    if len(days) == 1:
        return f"Day {days[0]}"
    if days == list(range(days[0], days[-1] + 1)):
        return f"Days {days[0]}–{days[-1]}"
    return "Days " + ", ".join(str(d) for d in days)


def render_overall_svg(title, day_count, st):
    """Terminal-style SVG summarizing geometric-mean relative performance across days."""
    names = list(st)
    metrics = [
        ("mean wall time (rel. to fastest)", {n: st[n]["mean_rel"] for n in names},
         lambda v: f"{v:.2f}×", {n: f"avg {fmt_time(st[n]['mean_avg'])}" for n in names}),
        ("peak memory (rel. to lowest)", {n: st[n]["rss_rel"] for n in names},
         lambda v: f"{v:.2f}×", {n: f"avg {fmt_bytes(st[n]['rss_avg'])}" for n in names}),
    ]
    W, pad_x, label_w, bar_w, row_h = 760, 28, 70, 420, 26
    font = "ui-monospace, SFMono-Regular, Menlo, Consolas, monospace"
    out, y = [], 0

    def text(x, y, s, fill="#c9d1d9", size=13, weight="normal", anchor="start"):
        out.append(f'<text x="{x}" y="{y}" fill="{fill}" font-size="{size}" font-weight="{weight}" '
                   f'text-anchor="{anchor}">{esc(s)}</text>')

    y += 38
    text(pad_x, y, title, fill="#ffffff", size=18, weight="bold")
    y += 22
    text(pad_x, y, f"geometric mean across {day_count} days · {flags(names)}", fill="#8b949e", size=11)
    for name, vals, fmt, extra in metrics:
        y += 36
        text(pad_x, y, name, fill="#ffffff", size=14, weight="bold")
        top, best = max(vals.values()), min(vals.values())
        y += 10
        for n in names:
            y += row_h
            w = max(2, bar_w * vals[n] / top) if top else 2
            text(pad_x, y, n, fill=HEX[n], weight="bold")
            out.append(f'<rect x="{pad_x + label_w}" y="{y - 14}" width="{bar_w}" height="18" rx="4" fill="#21262d"/>')
            out.append(f'<rect x="{pad_x + label_w}" y="{y - 14}" width="{w:.1f}" height="18" rx="4" fill="{HEX[n]}"/>')
            vx = pad_x + label_w + bar_w + 12
            win = vals[n] == best
            text(vx, y, fmt(vals[n]) + (" ★" if win else ""), fill="#3fb950" if win else "#c9d1d9",
                 weight="bold" if win else "normal")
            if n in extra:
                text(W - pad_x, y, extra[n], fill="#8b949e", size=11, anchor="end")
    y += 30
    for label, metric in (("fastest", "mean_rel"), ("least memory", "rss_rel")) if len(names) > 1 else ():
        order = sorted(names, key=lambda n: st[n][metric])
        rest = "  ".join(f"{n} {st[n][metric] / st[order[0]][metric]:.2f}×" for n in order[1:])
        y += 22
        out.append(f'<text x="{pad_x}" y="{y}" font-size="13" fill="#c9d1d9" xml:space="preserve">{esc(label)}: '
                   f'<tspan fill="{HEX[order[0]]}" font-weight="bold">{esc(order[0])}</tspan>'
                   f'<tspan fill="#8b949e">  ·  {esc(rest)}</tspan></text>')
    H = y + 28
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" '
            f'font-family="{font}">\n'
            f'<rect width="{W}" height="{H}" rx="12" fill="#0d1117" stroke="#30363d"/>\n'
            + "\n".join(out) + "\n</svg>\n")


def update_overall(readme_text):
    """Regenerate charts/overall.svg from all day charts currently listed in README.md."""
    day_matches = re.findall(r"!\[[^\]]*\]\((charts/day(\d+)[^)]*\.svg)\)", readme_text)
    entries = []
    for rel_path, day_num in day_matches:
        p = ROOT / rel_path
        if p.exists():
            parsed = parse_day_svg(p)
            if parsed:
                entries.append((int(day_num), parsed))
    if not entries:
        return readme_text
    all_langs = [n for n in HEX if any(n in d for _, d in entries)]
    ratios_mean = {n: [] for n in all_langs}
    ratios_rss = {n: [] for n in all_langs}
    raw_mean = {n: [] for n in all_langs}
    raw_rss = {n: [] for n in all_langs}
    for _, d in entries:
        best_mean = min(v["mean"] for v in d.values() if "mean" in v)
        best_rss = min(v["rss_peak"] for v in d.values() if "rss_peak" in v)
        for n, v in d.items():
            if "mean" in v:
                ratios_mean[n].append(v["mean"] / best_mean)
                raw_mean[n].append(v["mean"])
            if "rss_peak" in v:
                ratios_rss[n].append(v["rss_peak"] / best_rss)
                raw_rss[n].append(v["rss_peak"])
    st = {}
    for n in all_langs:
        if ratios_mean[n] and ratios_rss[n]:
            st[n] = {
                "mean_rel": statistics.geometric_mean(ratios_mean[n]),
                "rss_rel": statistics.geometric_mean(ratios_rss[n]),
                "mean_avg": statistics.fmean(raw_mean[n]),
                "rss_avg": statistics.fmean(raw_rss[n]),
            }
    if not st:
        return readme_text
    # Normalize relative scores so the overall winner is 1.00×
    min_m = min(v["mean_rel"] for v in st.values())
    min_r = min(v["rss_rel"] for v in st.values())
    for v in st.values():
        v["mean_rel"] /= min_m
        v["rss_rel"] /= min_r

    heading = f"Overall ({format_day_range([day_num for day_num, _ in entries])})"
    svg = Path("charts") / "overall.svg"
    (ROOT / svg).write_text(render_overall_svg(heading, len(entries), st))
    section = f"### {heading}\n\n![{heading} benchmark]({svg.as_posix()})"
    m = re.search(r"^### Overall[^\n]*\n\n!\[[^\n]*\]\(charts/overall\.svg\)$", readme_text, re.M)
    if m:
        readme_text = readme_text[:m.start()] + section + readme_text[m.end():]
    else:
        first_day = re.search(r"^### Day ", readme_text, re.M)
        if first_day:
            readme_text = readme_text[:first_day.start()] + section + "\n\n" + readme_text[first_day.start():]
        else:
            readme_text = readme_text.rstrip("\n") + "\n\n" + section + "\n"
    step(f"updated {bold('README.md')} + {bold(svg.as_posix())} {green('✓')}")
    return readme_text


def update_readme(day, st, sizes, scale, runs, warmup, scale_2d=False):
    readme = ROOT / "README.md"
    scale_label = f"{scale}×{scale}" if scale_2d else f"{scale}×"
    scale_slug = f"-x{scale}x{scale}" if scale_2d else f"-x{scale}"
    heading = f"Day {day}" + (f" ({scale_label} input)" if scale > 1 else "")
    svg = Path("charts") / (f"day{day}" + (scale_slug if scale > 1 else "") + ".svg")
    (ROOT / svg).parent.mkdir(exist_ok=True)
    (ROOT / svg).write_text(render_svg(heading, runs, warmup, st, sizes))
    section = f"### {heading}\n\n![{heading} benchmark]({svg.as_posix()})"
    text = readme.read_text()
    # replace this heading's chart (or an old text table) in place, else append
    m = re.search(rf"^### {re.escape(heading)}\n\n(?:```text\n.*?^```|!\[[^\n]*\]\([^\n]*\))$",
                  text, re.S | re.M)
    if m:
        text = text[:m.start()] + section + text[m.end():]
    else:
        text = text.rstrip("\n") + "\n\n" + section + "\n"
    text = update_overall(text)
    readme.write_text(text)
    step(f"updated {bold('README.md')} + {bold(svg.as_posix())} {green('✓')}")


def make_workdir(day, scale, tmp, scale_2d=False):
    """ROOT itself, or a temp dir holding {day}/input.txt scaled `scale` times (1D or 2D)."""
    if scale == 1:
        return ROOT
    data = (ROOT / day / "input.txt").read_bytes()
    (Path(tmp) / day).mkdir()
    if scale_2d:
        trailing_nl = data.endswith(b"\n")
        lines = data.splitlines()
        tiled = [line * scale for line in lines] * scale
        out = b"\n".join(tiled) + (b"\n" if trailing_nl else b"")
        (Path(tmp) / day / "input.txt").write_bytes(out)
        w, h = (len(lines[0]) if lines else 0), len(lines)
        step(f"scaled input {scale}×{scale} {dim(f'{w}×{h} → {w * scale}×{h * scale} ({fmt_bytes(len(data))} → {fmt_bytes(len(out))})')}")
    else:
        # join copies with a newline (multi-line) or space (single-line space-separated)
        # unless the file already ends with that separator, so boundary tokens never merge
        # (single-line character streams with no spaces are concatenated as-is)
        if b"\n" in data:
            sep = b"" if data.endswith(b"\n") else b"\n"
        elif b" " in data:
            sep = b"" if data.endswith(b" ") else b" "
        else:
            sep = b""
        out = sep.join([data] * scale)
        (Path(tmp) / day / "input.txt").write_bytes(out)
        step(f"scaled input {scale}× {dim(f'{fmt_bytes(len(data))} → {fmt_bytes(len(out))}')}")
    return Path(tmp)


def check_outputs(exes, workdir):
    runs = {n: subprocess.run([str(e)], cwd=workdir, capture_output=True, text=True)
            for n, e in exes.items()}
    crashed = {n: r for n, r in runs.items() if r.returncode}
    if crashed:
        step(red("program crashed ✗"))
        for n, r in crashed.items():
            print(f"  {COLORS[n](n)} exited with code {r.returncode}:\n{r.stdout}{r.stderr}")
        sys.exit(1)
    outs = {n: r.stdout + r.stderr for n, r in runs.items()}
    if len(set(outs.values())) == 1:
        step(f"outputs match {green('✓')} {dim(next(iter(outs.values())).strip().replace(chr(10), ' · '))}")
    else:
        step(red("outputs differ ✗"))
        for n, o in outs.items():
            print(f"  {COLORS[n](n)}:\n{o}")
        sys.exit(1)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("day", nargs="?", default="1")
    p.add_argument("-n", "--runs", type=int, default=100)
    p.add_argument("-w", "--warmup", type=int, default=10)
    p.add_argument("-s", "--scale", type=int, default=1,
                   help="benchmark on input.txt repeated N times (temp copy; input.txt is untouched)")
    p.add_argument("--2d", dest="scale_2d", action="store_true",
                   help="tile 2D grid inputs N×N (repeat each line N times and rows N times)")
    p.add_argument("--readme", action="store_true", help="write the results table into README.md")
    args = p.parse_args()
    if args.scale < 1:
        sys.exit(red("--scale must be at least 1"))
    exes = build(args.day)
    with tempfile.TemporaryDirectory(prefix="aoc-bench-") as tmp:
        workdir = make_workdir(args.day, args.scale, tmp, scale_2d=args.scale_2d)
        check_outputs(exes, workdir)
        step(f"warming up ({args.warmup}×) and benchmarking ({args.runs}×)")
        results = bench(exes, args.runs, args.warmup, workdir)
        os.chdir(ROOT)
    st, sizes = report(args.day, args.runs, args.warmup, exes, results, args.scale, scale_2d=args.scale_2d)
    if args.readme:
        update_readme(args.day, st, sizes, args.scale, args.runs, args.warmup, scale_2d=args.scale_2d)


if __name__ == "__main__":
    main()
