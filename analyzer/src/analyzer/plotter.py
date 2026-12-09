from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path
from typing import Callable

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
from matplotlib.lines import Line2D
from matplotlib.ticker import FuncFormatter

from .results import RunResult, describe

_FIG_W, _FIG_H = 12, 7
_PANEL_H = 1.8          # height of one run's panel in per-run timelines
_DPI = 150
_ALPHA_HIST = 0.35
_ALPHA_SCATTER = 0.3

_LATENCY_DIMS = [
    ("e2e", "e2e_delay_us", "Communication Delay (sent to received)"),
    ("application_e2e", "application_e2e_delay_us", "Application End-to-End Delay"),
    ("serialization", "serialization_us", "Serialization"),
    ("compression", "compression_us", "Compression"),
    ("transport", "transport_us", "Transport"),
    ("decompression", "decompression_us", "Decompression"),
    ("deserialization", "deserialization_us", "Deserialization"),
]

# hist + scatter per dimension, then latency_summary, reliability_throughput, ts_jitter, ts_throughput
N_FIGURES = 2 * len(_LATENCY_DIMS) + 4

_PERCENTILES = ("p50_us", "p95_us", "p99_us", "p999_us")
_PERCENTILE_LABELS = ("p50", "p95", "p99", "p99.9")

# Linear axes only: outliers beyond this quantile are counted, not drawn, so one stall cannot
# squash the whole distribution into a single bin.
_CLIP_Q = 0.999
# Values spanning more than this max/min ratio (2 decades) are drawn on a log axis instead.
_LOG_SPAN = 100.0


@dataclass(frozen=True)
class _Ctx:
    """Everything every figure needs: the runs and how each one is named and colored."""
    runs: list[RunResult]
    labels: list[str]
    caption: str
    colors: list

    @classmethod
    def of(cls, runs: list[RunResult]) -> _Ctx:
        labels, caption = describe(runs)
        cmap = plt.get_cmap("tab10")
        return cls(runs, labels, caption, [cmap(i % cmap.N) for i in range(len(runs))])


# ── Formatting helpers ────────────────────────────────────────────────────────

def _fmt(v: float) -> str:
    for div, suffix in ((1e9, "G"), (1e6, "M"), (1e3, "k")):
        if abs(v) >= div:
            return f"{v / div:.3g}{suffix}"
    return f"{v:.3g}"


def _fmt_us(v: float, _pos: object = None) -> str:
    for div, unit in ((1e6, "s"), (1e3, "ms")):
        if abs(v) >= div:
            return f"{v / div:.3g} {unit}"
    return f"{v:.3g} µs"


_US = FuncFormatter(_fmt_us)
_SI = FuncFormatter(lambda v, _pos: _fmt(v))


def _is_wide(values: np.ndarray) -> bool:
    """True when the positive values span more than _LOG_SPAN (a log axis reads better)."""
    pos = values[values > 0]
    return pos.size > 0 and pos.max() / pos.min() > _LOG_SPAN


def _na_label(runs: list[RunResult], col: str) -> str | None:
    """Return annotation string when all values for col are zero/NaN across all runs."""
    for run in runs:
        df = run.load_packets()
        if col in df.columns and df[col].abs().max() > 0:
            return None
    cfg = runs[0].config
    if "serialization" in col:
        return f"N/A (serializer={cfg.get('serializer', 'none')})"
    if "compression" in col:
        return f"N/A (compression={cfg.get('compression', 'none')})"
    return "N/A"


def _gray_note(ax: plt.Axes, text: str, size: int = 12) -> None:
    ax.text(0.5, 0.5, text, transform=ax.transAxes, ha="center", va="center",
            fontsize=size, color="gray")


def _series(runs: list[RunResult], col: str) -> list[pd.Series]:
    """Per-run non-NaN values of col (empty Series for runs that lack it), aligned with runs."""
    return [df[col].dropna() if col in (df := run.load_packets()).columns else pd.Series(dtype=float)
            for run in runs]


def _clip_hi(series: list[pd.Series]) -> float:
    """_CLIP_Q quantile over all runs combined (robust axis upper bound)."""
    return float(pd.concat(series).quantile(_CLIP_Q))


def _note_clipped(ax: plt.Axes, series: list[pd.Series], hi: float) -> None:
    n = sum(int((s > hi).sum()) for s in series)
    if n:
        ax.text(1.0, 1.005, f"{n} samples > {_fmt_us(hi)} (p{_CLIP_Q * 100:g}) not shown",
                transform=ax.transAxes, ha="right", va="bottom", fontsize=8, color="gray")


def _elapsed_s(df: pd.DataFrame) -> pd.Series:
    return (df["ts_received_ns"] - df["ts_received_ns"].iloc[0]) / 1e9


def _finish(fig: plt.Figure, ctx: _Ctx, title: str, out_dir: Path, stem: str) -> list[Path]:
    """Title, then one legend for the whole figure below the plots (never over data) headed by
    the caption of shared parameters; saved as PNG + PDF."""
    fig.suptitle(title, fontsize=13, fontweight="bold")
    handles = [Line2D([], [], color=c, linewidth=4) for c in ctx.colors]
    fig.legend(handles, ctx.labels, loc="outside lower center", ncol=min(len(ctx.runs), 5),
               frameon=False, fontsize=10, title=ctx.caption, title_fontproperties={"size": 9})
    paths = []
    for ext in ("png", "pdf"):
        p = out_dir / f"{stem}.{ext}"
        fig.savefig(p, dpi=_DPI if ext == "png" else None)
        paths.append(p)
    plt.close(fig)
    return paths


# ── Histogram ─────────────────────────────────────────────────────────────────

def _plot_hist(ctx: _Ctx, dim_key: str, col: str, title: str, out_dir: Path) -> list[Path]:
    fig, ax = plt.subplots(figsize=(_FIG_W, _FIG_H), layout="constrained")
    na = _na_label(ctx.runs, col)
    if na:
        _gray_note(ax, na, 14)
    else:
        # Shared bins across runs so distributions are comparable bin-for-bin
        series = _series(ctx.runs, col)
        allv = pd.concat(series).to_numpy()
        if _is_wide(allv):
            pos = allv[allv > 0]
            bins = np.geomspace(pos.min(), pos.max(), 61)
            ax.set_xscale("log")
        else:
            lo, hi = float(allv.min()), _clip_hi(series)
            bins = np.linspace(lo, hi if hi > lo else lo + 1.0, 61)
            _note_clipped(ax, series, bins[-1])
        for s, color in zip(series, ctx.colors):
            if not s.empty:
                ax.hist(s, bins=bins, histtype="stepfilled", alpha=_ALPHA_HIST, color=color,
                        edgecolor=color, linewidth=1.2)
        ax.xaxis.set_major_formatter(_US)
    ax.set_xlabel(title)
    ax.set_ylabel("Packets")
    return _finish(fig, ctx, f"{title} Distribution", out_dir, f"hist_{dim_key}")


# ── Per-run timelines (one panel per run, shared axes) ────────────────────────

def _plot_timeline(ctx: _Ctx, col: str, title: str, out_dir: Path, stem: str) -> list[Path]:
    na = _na_label(ctx.runs, col)
    n = 1 if na else len(ctx.runs)
    fig, axes = plt.subplots(n, 1, sharex=True, sharey=True, squeeze=False, layout="constrained",
                             figsize=(_FIG_W, max(_FIG_H * 0.6, _PANEL_H * n + 1.5)))
    axes = axes[:, 0]
    if na:
        _gray_note(axes[0], na, 14)
        return _finish(fig, ctx, f"{title} over Time", out_dir, stem)

    series = _series(ctx.runs, col)
    log = _is_wide(pd.concat(series).to_numpy())
    for ax, run, s, label, color in zip(axes, ctx.runs, series, ctx.labels, ctx.colors):
        ax.set_title(label, loc="left", fontsize=10, color=color, fontweight="bold")
        if s.empty:
            _gray_note(ax, "no data", 10)
            continue
        t = _elapsed_s(run.load_packets()).loc[s.index]
        pts = s > 0 if log else slice(None)  # log axis cannot show 0 (e.g. first jitter sample)
        ax.scatter(t[pts], s[pts], s=5, alpha=_ALPHA_SCATTER, color=color, linewidths=0)
        med = s.rolling(max(1, len(s) // 20), min_periods=1, center=True).median()
        ax.plot(t, med, color=color, linewidth=2.2)
        ax.grid(True, which="major", alpha=0.3)
    if log:
        axes[0].set_yscale("log")
    else:
        hi = _clip_hi(series) * 1.05
        axes[0].set_ylim(min(0.0, float(pd.concat(series).min())), hi)
        _note_clipped(axes[0], series, hi)
    axes[0].yaxis.set_major_formatter(_US)
    axes[-1].set_xlabel("Elapsed time (s)")
    fig.supylabel(title)
    return _finish(fig, ctx, f"{title} over Time (points: packets, line: rolling median)", out_dir, stem)


# ── Latency summary bar chart ──────────────────────────────────────────────────

def _plot_latency_summary(ctx: _Ctx, out_dir: Path) -> list[Path]:
    n_runs = len(ctx.runs)
    fig, axes = plt.subplots(1, len(_LATENCY_DIMS), figsize=(len(_LATENCY_DIMS) * 2.8, _FIG_H),
                             layout="constrained")
    x = np.arange(len(_PERCENTILES))
    width = 0.8 / n_runs

    for ax, (dim, _col, title) in zip(axes, _LATENCY_DIMS):
        vals = np.array([[((run.summary or {}).get("latency", {}).get(dim, {}).get(p) or 0.0)
                          for p in _PERCENTILES] for run in ctx.runs])
        for i, (row, color) in enumerate(zip(vals, ctx.colors)):
            ax.bar(x + (i - (n_runs - 1) / 2) * width, row, width, color=color)
        if not vals.any():  # e.g. summaries from older tool versions (e2e-only percentiles)
            _gray_note(ax, "N/A")
            ax.set_yticks([])
        else:
            if _is_wide(vals.ravel()):
                ax.set_yscale("log")
            ax.yaxis.set_major_formatter(_US)
            ax.grid(True, axis="y", which="major", alpha=0.3)
        ax.set_xticks(x, _PERCENTILE_LABELS, fontsize=8)
        ax.set_title(title, fontsize=10)

    return _finish(fig, ctx, "Latency Percentiles (p50 / p95 / p99 / p99.9)", out_dir,
                   "latency_summary")


# ── Reliability + throughput bar chart ─────────────────────────────────────────

def _receiver_drops(summary: dict) -> int:
    """Packets lost at the receiver itself (queue overflow, UDP reassembly timeout, CRC, decode)."""
    return sum(summary.get(k) or 0 for k in
               ("overflow_count", "fragment_timeout_count", "crc_error_count", "decode_error_count"))


def _plot_reliability_throughput(ctx: _Ctx, out_dir: Path) -> list[Path]:
    metrics: list[tuple[Callable[[dict], float | None], str, str]] = [
        (lambda s: s.get("packet_loss_pct"), "Packet Loss", "%"),
        (lambda s: s.get("out_of_order_count"), "Out-of-Order", "packets"),
        (lambda s: s.get("duplicate_count"), "Duplicates", "packets"),
        (_receiver_drops, "Receiver Drops\n(overflow+frag+crc+decode)", "packets"),
        (lambda s: s.get("throughput_bytes_per_sec"), "Throughput", "wire B/s"),
        (lambda s: s.get("throughput_msgs_per_sec"), "Throughput", "msg/s"),
    ]
    # Horizontal bars: run names read once on the shared y axis instead of rotated under each panel
    fig, axes = plt.subplots(1, len(metrics), sharey=True, layout="constrained",
                             figsize=(_FIG_W * 1.5, max(3.5, 0.6 * len(ctx.runs) + 2)))
    y = np.arange(len(ctx.runs))

    for ax, (get, title, unit) in zip(axes, metrics):
        vals = np.array([np.nan if (v := get(run.summary or {})) is None else float(v)
                         for run in ctx.runs])  # None: e.g. sentinel lost
        bars = ax.barh(y, np.nan_to_num(vals), color=ctx.colors)
        ax.bar_label(bars, labels=["n/a" if np.isnan(v) else _fmt(v) for v in vals],
                     fontsize=8, padding=2)
        if not np.nansum(vals):  # all zero: say so instead of an empty ±0.04 axis
            ax.set_xlim(0, 1)
            ax.set_xticks([])
            _gray_note(ax, "no events\n(all 0)", 11)
        else:
            ax.set_xlim(0, np.nanmax(vals) * 1.25)  # room for the value labels
            ax.xaxis.set_major_formatter(_SI)
        ax.set_title(title, fontsize=10)
        ax.set_xlabel(unit, fontsize=9)
    axes[0].set_yticks(y, ctx.labels)
    axes[0].invert_yaxis()  # first run on top, matching the legend order
    return _finish(fig, ctx, "Reliability & Throughput", out_dir, "reliability_throughput")


# ── Time series: throughput ────────────────────────────────────────────────────

def _plot_ts_throughput(ctx: _Ctx, out_dir: Path) -> list[Path]:
    fig, ax = plt.subplots(figsize=(_FIG_W, _FIG_H * 0.75), layout="constrained")
    for run, color in zip(ctx.runs, ctx.colors):
        df = run.load_packets()
        if df.empty:
            continue
        # 1-second bins; a trailing bin covering < half a second is dropped (it would read as
        # a throughput drop).
        t_s = _elapsed_s(df).to_numpy()
        n_bins = int(round(t_s.max()))
        if n_bins < 1:
            continue
        sec = np.floor(t_s).astype(np.int64)
        mps = np.bincount(sec[sec < n_bins], minlength=n_bins)
        ax.plot(np.arange(n_bins) + 0.5, mps, color=color, linewidth=1.8, marker="o", markersize=3)
    ax.set_xlabel("Elapsed time (s)")
    ax.set_ylabel("Messages / s (1 s bins)")
    ax.set_ylim(bottom=0)
    ax.grid(True, alpha=0.3)
    return _finish(fig, ctx, "Throughput over Time", out_dir, "ts_throughput")


# ── Public entry points ────────────────────────────────────────────────────────

def generate_all(
    runs: list[RunResult],
    out_dir: Path,
    progress_cb: Callable[[str], None] | None = None,
) -> list[Path]:
    def tick(name: str) -> None:
        if progress_cb:
            progress_cb(name)

    ctx = _Ctx.of(runs)
    out: list[Path] = []
    for dim_key, col, title in _LATENCY_DIMS:
        tick(f"hist_{dim_key}")
        out += _plot_hist(ctx, dim_key, col, title, out_dir)
        tick(f"scatter_{dim_key}")
        out += _plot_timeline(ctx, col, title, out_dir, f"scatter_{dim_key}")

    tick("latency_summary")
    out += _plot_latency_summary(ctx, out_dir)
    tick("reliability_throughput")
    out += _plot_reliability_throughput(ctx, out_dir)
    tick("ts_jitter")
    out += _plot_timeline(ctx, "jitter_us", "Jitter", out_dir, "ts_jitter")
    tick("ts_throughput")
    out += _plot_ts_throughput(ctx, out_dir)
    return out
