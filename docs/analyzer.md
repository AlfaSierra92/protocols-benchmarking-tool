# Analyzer

The `analyzer/` directory contains a standalone Python CLI tool for visualizing and comparing benchmark runs. It is completely independent of the C++ build system.

**Requirements:** Python 3.11+, [uv](https://docs.astral.sh/uv/)

## Setup

```bash
cd analyzer
uv sync
```

## Usage

```bash
# List available runs without generating plots
uv run analyzer --list-only

# Interactive comparison (default: reads from ../results or $PBT_OUTPUT_DIR)
uv run analyzer

# Override results directory
uv run analyzer --results-dir /path/to/results

# Override plot output parent directory (default: ./plots/)
uv run analyzer --out-dir /tmp/analysis
```

### Workflow

1. The tool scans the results directory and displays a numbered table sorted by protocol → serializer → compression.
2. Runs missing `config.json`, `summary.json`, or `packets.csv` are shown as `incomplete` and cannot be selected.
3. You enter a comma-separated list of run numbers (e.g. `1,3`).
4. The tool validates that all selected runs share the same `message_rate_hz`, `payload_size_bytes`, and `duration_s`. Mismatches cause a hard exit with a diff table.
5. Figures are generated in a timestamped subfolder and a summary is printed.

### Results Directory Resolution

Priority (highest first):

1. `--results-dir` CLI flag
2. `PBT_OUTPUT_DIR` environment variable
3. `../results` (relative to `analyzer/`)

## Output

Each session creates a timestamped subfolder:

```
plots/20260625_143022_500hz_512B_10s/
├── hist_e2e.png / .pdf
├── hist_application_e2e.png / .pdf
├── hist_serialization.png / .pdf
├── hist_compression.png / .pdf
├── hist_transport.png / .pdf
├── hist_decompression.png / .pdf
├── hist_deserialization.png / .pdf
├── scatter_e2e.png / .pdf
├── scatter_application_e2e.png / .pdf
├── scatter_serialization.png / .pdf
├── scatter_compression.png / .pdf
├── scatter_transport.png / .pdf
├── scatter_decompression.png / .pdf
├── scatter_deserialization.png / .pdf
├── latency_summary.png / .pdf
├── reliability_throughput.png / .pdf
├── ts_jitter.png / .pdf
└── ts_throughput.png / .pdf
```

36 files total (18 figures × PNG + PDF).

## Plot Descriptions

### Distribution plots (per latency dimension)

| File | Source | Description |
|------|--------|-------------|
| `hist_{dim}` | `packets.csv` | Overlaid semi-transparent filled histograms (alpha 0.35, solid outline), one per run, shared bins. Log-spaced bins/axis when values span > 2 decades. Dimensions with all-zero values (e.g. `serialization` when `serializer=none`) are annotated as N/A. |
| `scatter_{dim}` | `packets.csv` | One panel per run (shared x/y axes): every packet as a faint point (x = elapsed seconds from first received packet) + rolling median as a bold line of the same color (window = 5% of packet count). Log y-axis when values span > 2 decades. `scatter_e2e` is the communication delay timeline; `scatter_application_e2e` measures raw-payload availability through successful decoding. |

Latency dimensions: `e2e` (legacy sent→received communication), `application_e2e` (created→deserialized), `serialization`, `compression`, `transport`, `decompression`, `deserialization`.

### Summary & reliability plots

| File | Source | Description |
|------|--------|-------------|
| `latency_summary` | `summary.json` | Grouped bar chart: p50 / p95 / p99 / p99.9 for each latency dimension, one bar per run. Log y-axis per panel when values span > 2 decades. |
| `reliability_throughput` | `summary.json` | 6-panel horizontal bar chart (runs on the shared y-axis): `packet_loss_pct`, `out_of_order_count`, `duplicate_count`, receiver drops (overflow + fragment timeout + CRC + decode errors), `throughput_bytes_per_sec`, `throughput_msgs_per_sec`. All-zero panels read "no events". |

### Time series plots

| File | Source | Description |
|------|--------|-------------|
| `ts_jitter` | `packets.csv` | Jitter vs elapsed time, same per-run panel style as `scatter_{dim}`. |
| `ts_throughput` | `packets.csv` | Messages/s in 1-second bins, one line per run (bytes/s is in `reliability_throughput`). |

### Visual conventions

- Colors: `tab10` palette, one color per run.
- Legend labels: only the fields that differ across the selected runs (e.g. `TCP`, `MQTT QoS 1`, `ZMQ push/pull`, `TCP · serializer=protobuf`); runs with identical configs are told apart by folder name.
- Caption (legend heading): the fields every run shares, e.g. `serializer=none · compression=none · 50 Hz · 4000 B · 10 s · 5 runs`.
- One legend per figure, below the plots.
- Latency axes in readable units (`µs`, `ms`, `s`).
- 150 DPI PNG + vector PDF.
- All figures are saved only (no interactive window).

## Comparability Rules

Two runs are **Comparable** if and only if they share the same values for:

- `message_rate_hz`
- `payload_size_bytes`
- `duration_s`

Selecting non-comparable runs aborts with exit code 1 and prints a diff table identifying the mismatched parameters.
