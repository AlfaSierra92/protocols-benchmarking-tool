from __future__ import annotations

import json
import os
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

import pandas as pd


@dataclass
class RunResult:
    folder: Path
    label: str
    config: dict[str, Any]
    summary: dict[str, Any] | None
    _packets: pd.DataFrame | None = field(default=None, repr=False, compare=False)

    @property
    def complete(self) -> bool:
        return self.summary is not None and (self.folder / "packets.csv").exists()

    def load_packets(self) -> pd.DataFrame:
        """Measured packets only: warmup, CRC-failed and undecodable rows dropped.

        Older CSVs without is_warmup/decode_ok columns are taken as-is for those filters.
        """
        if self._packets is None:
            df = pd.read_csv(self.folder / "packets.csv")
            keep = pd.Series(True, index=df.index)
            if "is_warmup" in df.columns:
                keep &= df["is_warmup"] == 0
            for col in ("crc_ok", "decode_ok"):
                if col in df.columns:
                    keep &= df[col] == 1
            self._packets = df[keep].reset_index(drop=True)
        return self._packets


_PROTOCOL_NAMES = {"tcp": "TCP", "udp": "UDP", "zmq_tcp": "ZMQ", "mqtt_tcp": "MQTT"}


def _protocol_name(c: dict) -> str:
    proto = c.get("protocol", "?")
    name = _PROTOCOL_NAMES.get(proto, proto)
    if proto == "mqtt_tcp":  # nodelay: client socket without Nagle (mqtt_tcp_nodelay)
        return f"{name} QoS {c.get('mqtt_qos', '?')}" + (" nodelay" if c.get("mqtt_tcp_nodelay") else "")
    if proto == "zmq_tcp":
        return f"{name} {c.get('zmq_pattern', '?').replace('_', '/')}"
    return name


def payload_label(c: dict) -> str:
    """payload_size_bytes only applies to random payloads; file payloads are named by file."""
    if c.get("payload_file") and c.get("payload_format", "random") != "random":
        return Path(c["payload_file"]).stem
    return f"{c.get('payload_size_bytes', '?')} B"


def describe(runs: list[RunResult]) -> tuple[list[str], str]:
    """Per-run labels made only of the fields that differ across runs, plus a caption with the
    fields every run shares (shown once per figure instead of repeated in every label)."""
    rows = [(_protocol_name(r.config), f"serializer={r.config.get('serializer', '?')}",
             f"compression={r.config.get('compression', '?')}") for r in runs]
    varies = [len(set(col)) > 1 for col in zip(*rows)]
    labels = [" · ".join(f for f, v in zip(row, varies) if v) for row in rows]
    if len(set(labels)) < len(labels):  # identical configs: only the run tells them apart
        labels = [" · ".join(filter(None, (lab, r.label))) for lab, r in zip(labels, runs)]
    c = runs[0].config
    common = [f for f, v in zip(rows[0], varies) if not v]
    common += [f"{c.get('message_rate_hz', '?')} Hz", payload_label(c),
               f"{c.get('duration_s', '?')} s", f"{len(runs)} runs"]
    return labels, " · ".join(common)


def _resolve_results_dir(results_dir: Path | None) -> Path:
    if results_dir is not None:
        return results_dir
    env = os.environ.get("PBT_OUTPUT_DIR")
    if env:
        return Path(env)
    return Path(__file__).parent.parent.parent.parent / "results"


def scan(results_dir: Path | None = None) -> list[RunResult]:
    root = _resolve_results_dir(results_dir)
    if not root.exists():
        return []

    runs: list[RunResult] = []
    for entry in sorted(root.iterdir()):
        if not entry.is_dir():
            continue
        cfg_path = entry / "config.json"
        sum_path = entry / "summary.json"
        pkt_path = entry / "packets.csv"

        if not cfg_path.exists():
            continue

        config = json.loads(cfg_path.read_text())
        summary = json.loads(sum_path.read_text()) if sum_path.exists() else None
        complete = summary is not None and pkt_path.exists()

        if not complete:
            summary = None

        runs.append(RunResult(
            folder=entry,
            label=entry.name,
            config=config,
            summary=summary,
        ))

    runs.sort(key=lambda r: (
        r.config.get("protocol", ""),
        r.config.get("serializer", ""),
        r.config.get("compression", ""),
    ))
    return runs
