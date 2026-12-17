#!/usr/bin/env python3
"""Read-only gate for the supplemental QA-010 guest and host endurance logs."""
import argparse
import json
import math
import re
from pathlib import Path

TARGET_SECONDS = 86400
GUEST_GAP_LIMIT = 360
HOST_GAP_LIMIT = 120


def need(condition, message):
    if not condition:
        raise ValueError(message)


def numeric(row, key):
    value = row.get(key)
    need(type(value) in (int, float) and math.isfinite(value), f"invalid {key}")
    return value


def records(path):
    raw = path.read_bytes()
    need(raw and raw.endswith(b"\n"), f"{path.name}: empty or incomplete last line")
    rows = [json.loads(line) for line in raw.splitlines()]
    need(all(isinstance(row, dict) for row in rows), f"{path.name}: expected objects")
    return rows


def clocks(rows, limit, name):
    elapsed = [numeric(r, "elapsed") for r in rows]
    wall = [numeric(r, "utc") for r in rows]
    need(elapsed[0] >= 0, f"{name}: negative elapsed")
    for label, values in (("elapsed", elapsed), ("wall", wall)):
        need(all(0 < b - a < limit for a, b in zip(values, values[1:])),
             f"{name}: {label} reversed or gap >= {limit}s")
    return elapsed[-1] - elapsed[0], wall[-1] - wall[0]


def check(guest, host):
    need(len(guest) >= 2 and guest[0].get("event") == "start", "missing guest start/sample")
    need(guest[0].get("target_seconds") == TARGET_SECONDS and
         guest[0].get("interval_seconds") == 300, "unexpected target/interval")
    need(numeric(guest[0], "elapsed") < 1, "guest start elapsed is not near zero")
    complete = guest[-1].get("event") == "complete"
    samples = guest[1:-1] if complete else guest[1:]
    need(samples, "no guest samples")
    for index, row in enumerate(samples, 1):
        need(row.get("event") == "sample" and type(row.get("sample")) is int
             and row["sample"] == index, "guest sample missing or out of order")
        for prefix, pattern in (("native", r"^SP5 smoke RESULT 9/9\s*$"),
                                ("python", r"^RESULT 6/6\s*$")):
            need(row.get(prefix + "_pass") is True and
                 type(row.get(prefix + "_exit")) is int and row[prefix + "_exit"] == 0
                 and isinstance(row.get(prefix + "_output"), str)
                 and re.search(pattern, row[prefix + "_output"], re.M),
                 f"guest sample {index}: {prefix} probe failed")
        if index == 1:
            need(row.get("gap") is None, "first guest sample gap must be null")
        else:
            need(0 < numeric(row, "gap") < GUEST_GAP_LIMIT,
                 f"guest sample {index}: reported gap invalid")
    # Completion is emitted immediately after its sample; only sample timestamps
    # must be strictly increasing, since the guest clock has limited resolution.
    ge, gw = clocks(guest[:1] + samples, GUEST_GAP_LIMIT, "guest")
    need(len(host) >= 2 and all(r.get("state") == "running" and
         type(r.get("rc")) is int and r["rc"] == 0 for r in host),
         "host monitor missing or VM not continuously running")
    need(0 <= numeric(host[0], "elapsed") < 1, "host monitor start missing")
    he, hw = clocks(host, HOST_GAP_LIMIT, "host")
    outcome = {"status": "IN_PROGRESS", "samples": len(samples),
               "guest_elapsed_seconds": round(ge, 3),
               "guest_wall_seconds": round(gw, 3),
               "host_elapsed_seconds": round(he, 3),
               "host_wall_seconds": round(hw, 3)}
    if complete:
        end = guest[-1]
        need(end.get("status") == "PASS" and
             type(end.get("samples")) is int and end["samples"] == len(samples),
             "guest completion failed or count mismatched")
        for field in ("elapsed", "utc"):
            delta = numeric(end, field) - numeric(samples[-1], field)
            need(0 <= delta < GUEST_GAP_LIMIT, "completion clock invalid")
        need(min(ge, gw, he, hw) >= TARGET_SECONDS,
             "less than 24 hours on a required clock")
        need(he >= ge - HOST_GAP_LIMIT and hw >= gw - HOST_GAP_LIMIT,
             "host coverage shorter than guest run")
        outcome["status"] = "SUPPLEMENTAL_PASS"
    return outcome


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--run-dir", type=Path, required=True)
    args = p.parse_args()
    try:
        result = check(records(args.run_dir / "serial.log"),
                       records(args.run_dir / "host.jsonl"))
    except (ValueError, OSError, UnicodeError) as exc:
        print(json.dumps({"status": "INVALID_OR_FAILED", "reason": str(exc)}))
        return 1
    print(json.dumps(result, indent=2))
    return 0 if result["status"] == "SUPPLEMENTAL_PASS" else 2


if __name__ == "__main__":
    raise SystemExit(main())
