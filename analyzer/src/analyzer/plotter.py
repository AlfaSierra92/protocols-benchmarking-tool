from __future__ import annotations

from pathlib import Path
from typing import Callable

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

from .results import RunResult

_FIG_W, _FIG_H = 12, 7
_DPI = 150
_ALPHA_HIST = 0.35
_ALPHA_SCATTER = 0.25

_LATENCY_DIMS = [
    ("e2e", "e2e_delay_us", "End-to-End Delay"),
    ("serialization", "serialization_us", "Serialization"),
    ("compression", "compression_us", "Compression"),
    ("transport", "transport_us", "Transport"),
    ("decompression", "decompression_us", "Decompression"),
    ("deserialization", "deserialization_us", "Deserialization"),
]

_PERCENTILES = ("p50_us", "p95_us", "p99_us", "p999_us")
_PERCENTILE_LABELS = ("p50", "p95", "p99", "p99.9")

# Axis upper bound for latency plots: outliers beyond this quantile are counted, not drawn,
# so one stall cannot squash the whole distribution into a single bin.
_CLIP_Q = 0.999


def _na_label(runs: list[RunResult], col: str) -> str | None:
    """Return annotation string when all values for col are zero/NaN across all runs."""
    for run in runs:
        df = run.load_packets()
        if col in df.columns and df[col].abs().max() > 0:
            return None
    # Derive which dimension is absent from config
    cfg = runs[0].config
    if "serialization" in col or "deserialization" in col:
        return f"N/A (serializer={cfg.get('serializer', 'none')})"
    if "compression" in col or "decompression" in col:
        return f"N/A (compression={cfg.get('compression', 'none')})"
    return "N/A"


def _series(runs: list[RunResult], col: str) -> list[pd.Series]:
    out = (run.load_packets()[col].dropna() for run in runs if col in run.load_packets().columns)
    return [s for s in out if not s.empty]


def _clip_hi(series: list[pd.Series]) -> float:
    """_CLIP_Q quantile over all runs combined (robust axis upper bound)."""
    return float(pd.concat(series).quantile(_CLIP_Q)) if series else 0.0


def _note_clipped(ax: plt.Axes, series: list[pd.Series], hi: float) -> None:
    n = sum(int((s > hi).sum()) for s in series)
    if n:
        ax.text(1.0, 1.005, f"{n} samples > {hi:.1f} µs (p{_CLIP_Q * 100:g}) not shown",
                transform=ax.transAxes, ha="right", va="bottom", fontsize=8, color="gray")


def _clip_y(ax: plt.Axes, series: list[pd.Series]) -> None:
    hi = _clip_hi(series)
    if hi > 0:
        lo = min(0.0, float(min(s.min() for s in series)))
        ax.set_ylim(lo, hi * 1.05)
        _note_clipped(ax, series, hi * 1.05)


def _elapsed_s(df: pd.DataFrame) -> pd.Series:
    t0 = df["ts_received_ns"].iloc[0]
    return (df["ts_received_ns"] - t0) / 1e9


def _save(fig: plt.Figure, out_dir: Path, stem: str) -> list[Path]:
    paths = []
    for ext in ("png", "pdf"):
        p = out_dir / f"{stem}.{ext}"
        fig.savefig(p, dpi=_DPI if ext == "png" else None, bbox_inches="tight")
        paths.append(p)
    plt.close(fig)
    return paths


def _colors(n: int) -> list:
    cmap = plt.get_cmap("tab10")
    return [cmap(i) for i in range(n)]


# ── Histogram ─────────────────────────────────────────────────────────────────

def _plot_hist(runs: list[RunResult], dim_key: str, col: str, title: str, out_dir: Path) -> list[Path]:
    fig, ax = plt.subplots(figsize=(_FIG_W, _FIG_H))
    colors = _colors(len(runs))
    na = _na_label(runs, col)

    if na:
        ax.text(0.5, 0.5, na, transform=ax.transAxes,
                ha="center", va="center", fontsize=14, color="gray")
    else:
        # Shared bins across runs so distributions are comparable bin-for-bin
        series = _series(runs, col)
        lo, hi = float(min(s.min() for s in series)), _clip_hi(series)
        bins = np.linspace(lo, hi if hi > lo else lo + 1.0, 61)
        for run, color in zip(runs, colors):
            df = run.load_packets()
            if col not in df.columns:
                continue
            data = df[col].dropna()
            ax.hist(data, bins=bins, alpha=_ALPHA_HIST, color=color, label=run.legend,
                    histtype="stepfilled", edgecolor=color, linewidth=1.2)
        _note_clipped(ax, series, bins[-1])

    ax.set_xlabel(f"{title} (µs)")
    ax.set_ylabel("Count")
    ax.set_title(f"{title} Distribution")
    if not na:
        ax.legend()
    fig.tight_layout()
    return _save(fig, out_dir, f"hist_{dim_key}")


# ── Scatter ────────────────────────────────────────────────────────────────────

def _plot_scatter(runs: list[RunResult], dim_key: str, col: str, title: str, out_dir: Path) -> list[Path]:
    fig, ax = plt.subplots(figsize=(_FIG_W, _FIG_H))
    colors = _colors(len(runs))
    na = _na_label(runs, col)

    if na:
        ax.text(0.5, 0.5, na, transform=ax.transAxes,
                ha="center", va="center", fontsize=14, color="gray")
    else:
        for run, color in zip(runs, colors):
            df = run.load_packets()
            if col not in df.columns:
                continue
            t = _elapsed_s(df)
            ax.scatter(t, df[col], s=4, alpha=_ALPHA_SCATTER, color=color, label=run.legend, linewidths=0)
        _clip_y(ax, _series(runs, col))

    ax.set_xlabel("Elapsed time (s)")
    ax.set_ylabel(f"{title} (µs)")
    ax.set_title(f"{title} per Packet")
    if not na:
        ax.legend(markerscale=3)
    fig.tight_layout()
    return _save(fig, out_dir, f"scatter_{dim_key}")


# ── Latency summary bar chart ──────────────────────────────────────────────────

def _plot_latency_summary(runs: list[RunResult], out_dir: Path) -> list[Path]:
    dims = [d[0] for d in _LATENCY_DIMS]
    n_dims = len(dims)
    n_pct = len(_PERCENTILES)
    n_runs = len(runs)
    colors = _colors(n_runs)

    fig, axes = plt.subplots(1, n_dims, figsize=(n_dims * 2.5, _FIG_H), sharey=False)
    if n_dims == 1:
        axes = [axes]

    x = np.arange(n_pct)
    width = 0.8 / n_runs

    for ax, dim in zip(axes, dims):
        any_data = False
        for i, (run, color) in enumerate(zip(runs, colors)):
            lat = (run.summary or {}).get("latency", {}).get(dim, {})
            vals = [lat.get(p) or 0.0 for p in _PERCENTILES]
            any_data |= any(v != 0.0 for v in vals)
            offset = (i - (n_runs - 1) / 2) * width
            ax.bar(x + offset, vals, width, color=color, label=run.legend)
        if not any_data:  # e.g. summaries from older tool versions (e2e-only percentiles)
            ax.text(0.5, 0.5, "N/A", transform=ax.transAxes, ha="center", va="center",
                    fontsize=12, color="gray")
            ax.set_yticks([])
        ax.set_xticks(x)
        ax.set_xticklabels(_PERCENTILE_LABELS, fontsize=8)
        ax.set_title(dim, fontsize=9)
        ax.set_ylabel("µs")

    handles = [plt.Rectangle((0, 0), 1, 1, color=colors[i]) for i in range(n_runs)]
    labels = [r.legend for r in runs]
    fig.legend(handles, labels, loc="upper center", ncol=n_runs, bbox_to_anchor=(0.5, 1.02))
    fig.suptitle("Latency Summary (p50 / p95 / p99 / p99.9)", y=1.05)
    fig.tight_layout()
    return _save(fig, out_dir, "latency_summary")


# ── Reliability + throughput bar chart ─────────────────────────────────────────

def _fmt(v: float) -> str:
    for div, suffix in ((1e9, "G"), (1e6, "M"), (1e3, "k")):
        if abs(v) >= div:
            return f"{v / div:.3g}{suffix}"
    return f"{v:.3g}"


def _receiver_drops(summary: dict) -> int:
    """Packets lost at the receiver itself (queue overflow, UDP reassembly timeout, CRC, decode)."""
    return sum(summary.get(k) or 0 for k in
               ("overflow_count", "fragment_timeout_count", "crc_error_count", "decode_error_count"))


def _plot_reliability_throughput(runs: list[RunResult], out_dir: Path) -> list[Path]:
    metrics: list[tuple[Callable[[dict], float | None], str, str]] = [
        (lambda s: s.get("packet_loss_pct"), "Packet Loss", "%"),
        (lambda s: s.get("out_of_order_count"), "Out-of-Order", "packets"),
        (lambda s: s.get("duplicate_count"), "Duplicates", "packets"),
        (_receiver_drops, "Receiver Drops\n(overflow+frag+crc+decode)", "packets"),
        (lambda s: s.get("throughput_bytes_per_sec"), "Throughput", "B/s"),
        (lambda s: s.get("throughput_msgs_per_sec"), "Throughput", "msg/s"),
    ]
    colors = _colors(len(runs))
    fig, axes = plt.subplots(1, len(metrics), figsize=(_FIG_W * 1.5, _FIG_H))
    x = np.arange(len(runs))

    for ax, (get, title, unit) in zip(axes, metrics):
        raw = [get(run.summary or {}) for run in runs]
        vals = [np.nan if v is None else float(v) for v in raw]  # None: e.g. sentinel lost
        bars = ax.bar(x, np.nan_to_num(vals), color=colors[:len(runs)])
        ax.bar_label(bars, labels=["n/a" if np.isnan(v) else _fmt(v) for v in vals],
                     fontsize=7, padding=2)
        if not np.nansum(vals):  # all zero: say so instead of an empty ±0.04 axis
            ax.set_ylim(0, 1)
            ax.set_yticks([])
            ax.text(0.5, 0.5, "no events\n(all 0)", transform=ax.transAxes,
                    ha="center", va="center", fontsize=11, color="gray")
        ax.set_title(title, fontsize=9)
        ax.set_ylabel(unit, fontsize=8)
        ax.set_xticks(x)
        ax.set_xticklabels([r.legend for r in runs], rotation=30, ha="right", fontsize=7)

    fig.suptitle("Reliability & Throughput")
    fig.tight_layout()
    return _save(fig, out_dir, "reliability_throughput")


# ── Time series: e2e ──────────────────────────────────────────────────────────

def _plot_ts_e2e(runs: list[RunResult], out_dir: Path) -> list[Path]:
    fig, ax = plt.subplots(figsize=(_FIG_W, _FIG_H))
    colors = _colors(len(runs))
    for run, color in zip(runs, colors):
        df = run.load_packets()
        t = _elapsed_s(df)
        y = df["e2e_delay_us"]
        ax.scatter(t, y, s=4, alpha=_ALPHA_SCATTER, color=color, linewidths=0)
        win = max(1, len(df) // 20)
        med = y.rolling(win, min_periods=1, center=True).median()
        ax.plot(t, med, color=color, linewidth=1.5, label=run.legend)
    ax.set_xlabel("Elapsed time (s)")
    _clip_y(ax, _series(runs, "e2e_delay_us"))
    ax.set_ylabel("End-to-End Delay (µs)")
    ax.set_title("End-to-End Delay over Time")
    ax.legend()
    fig.tight_layout()
    return _save(fig, out_dir, "ts_e2e")


# ── Time series: jitter ────────────────────────────────────────────────────────

def _plot_ts_jitter(runs: list[RunResult], out_dir: Path) -> list[Path]:
    fig, ax = plt.subplots(figsize=(_FIG_W, _FIG_H))
    colors = _colors(len(runs))
    for run, color in zip(runs, colors):
        df = run.load_packets()
        t = _elapsed_s(df)
        y = df["jitter_us"]
        ax.scatter(t, y, s=4, alpha=_ALPHA_SCATTER, color=color, linewidths=0)
        win = max(1, len(df) // 20)
        med = y.rolling(win, min_periods=1, center=True).median()
        ax.plot(t, med, color=color, linewidth=1.5, label=run.legend)
    ax.set_xlabel("Elapsed time (s)")
    _clip_y(ax, _series(runs, "jitter_us"))
    ax.set_ylabel("Jitter (µs)")
    ax.set_title("Jitter over Time")
    ax.legend()
    fig.tight_layout()
    return _save(fig, out_dir, "ts_jitter")


# ── Time series: throughput ────────────────────────────────────────────────────

def _plot_ts_throughput(runs: list[RunResult], out_dir: Path) -> list[Path]:
    fig, ax1 = plt.subplots(figsize=(_FIG_W, _FIG_H))
    ax2 = ax1.twinx()
    colors = _colors(len(runs))

    for run, color in zip(runs, colors):
        df = run.load_packets()
        if df.empty:
            continue
        # 1-second bins; a trailing bin covering < half a second is dropped (it would read as
        # a throughput drop). Wire bytes, matching summary.json throughput_bytes_per_sec.
        t_s = _elapsed_s(df).values
        sec = np.floor(t_s).astype(np.int64)
        n_bins = int(round(t_s.max()))
        if n_bins < 1:
            continue
        full = sec < n_bins
        mps = np.bincount(sec[full], minlength=n_bins)
        bps = np.bincount(sec[full], weights=df["wire_size_bytes"].values[full], minlength=n_bins)
        bin_centers = np.arange(n_bins) + 0.5

        ax1.plot(bin_centers, bps, color=color, linewidth=1.5, label=run.legend)
        ax2.plot(bin_centers, mps, color=color, linewidth=1.0, linestyle="--")

    ax1.set_xlabel("Elapsed time (s)")
    ax1.set_ylabel("Throughput (wire B/s)")
    ax2.set_ylabel("Throughput (msg/s)")
    ax1.set_title("Throughput over Time (solid=B/s, dashed=msg/s)")
    ax1.legend(loc="upper left")
    fig.tight_layout()
    return _save(fig, out_dir, "ts_throughput")


# ── Public entry points ────────────────────────────────────────────────────────

def generate_all(
    runs: list[RunResult],
    out_dir: Path,
    progress_cb: Callable[[str], None] | None = None,
) -> list[Path]:
    def tick(name: str) -> None:
        if progress_cb:
            progress_cb(name)

    out: list[Path] = []

    for dim_key, col, title in _LATENCY_DIMS:
        tick(f"hist_{dim_key}")
        out += _plot_hist(runs, dim_key, col, title, out_dir)
        tick(f"scatter_{dim_key}")
        out += _plot_scatter(runs, dim_key, col, title, out_dir)

    tick("latency_summary")
    out += _plot_latency_summary(runs, out_dir)

    tick("reliability_throughput")
    out += _plot_reliability_throughput(runs, out_dir)

    tick("ts_e2e")
    out += _plot_ts_e2e(runs, out_dir)

    tick("ts_jitter")
    out += _plot_ts_jitter(runs, out_dir)

    tick("ts_throughput")
    out += _plot_ts_throughput(runs, out_dir)

    return out
