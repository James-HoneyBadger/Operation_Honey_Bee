#!/usr/bin/env python3
"""Read-only smoke gate for normalized SP5 evidence; not a release verdict."""
import argparse
import datetime as dt
import json
import math
import sys
from pathlib import Path

A_FILES = ["A-boot%02d.jsonl" % n for n in range(1, 21)]
LOG_FILES = ["boots.jsonl"] + A_FILES + ["B-soak.jsonl"]
MANUAL_FILES = ["comparison.log", "interruption.log", "kernel-interruption.log",
                "restore.log", "verdict.py"]
MIN_SECONDS = 86400
MAX_GAP = 360


class Invalid(ValueError):
    pass


def require(condition, message):
    if not condition:
        raise Invalid(message)


def timestamp(value):
    require(isinstance(value, str), "timestamp must be a string")
    try:
        t = dt.datetime.fromisoformat(value.replace("Z", "+00:00"))
    except ValueError:
        raise Invalid("invalid ISO-8601 timestamp")
    require(t.tzinfo is not None and t.utcoffset() is not None,
            "timestamp must include timezone")
    return t


def finite_number(value):
    return type(value) in (int, float) and math.isfinite(value)


def read_log(path):
    records = []
    with path.open(encoding="utf-8") as stream:
        for lineno, line in enumerate(stream, 1):
            if not line.strip():
                continue
            try:
                record = json.loads(line)
                require(isinstance(record, dict), "record must be an object")
                timestamp(record.get("timestamp"))
                require(finite_number(record.get("monotonic")) and
                        record["monotonic"] >= 0, "invalid monotonic value")
                require(type(record.get("samples")) is int and
                        record["samples"] >= 1, "samples must be positive integer")
                require(type(record.get("completed", False)) is bool,
                        "completed must be boolean")
                blockers = record.get("blockers", [])
                require(isinstance(blockers, list) and all(
                    isinstance(b, str) and b.strip() for b in blockers),
                    "invalid blockers")
                require(not blockers, "reported blockers: " + ", ".join(blockers))
                for field, total in (("native_probes", 9), ("python_tests", 6)):
                    result = record.get(field)
                    require(isinstance(result, dict), field + " missing or invalid")
                    require(type(result.get("passed")) is int and
                            type(result.get("total")) is int and
                            result["passed"] == total and result["total"] == total,
                            field + " must be %d/%d" % (total, total))
                records.append(record)
            except (Invalid, ValueError, OverflowError) as exc:
                raise Invalid("%s:%d: %s" % (path.name, lineno, exc))
    require(bool(records), path.name + ": empty log")
    return records


def ordered(records, label, max_gap=None):
    for i, (previous, current) in enumerate(zip(records, records[1:]), 2):
        mono = current["monotonic"] - previous["monotonic"]
        wall = (timestamp(current["timestamp"]) -
                timestamp(previous["timestamp"])).total_seconds()
        require(mono > 0 and wall > 0,
                "%s: non-increasing clock at record %d" % (label, i))
        if max_gap is not None:
            require(mono < max_gap and wall < max_gap,
                    "%s: clock gap >= %ds at record %d" % (label, max_gap, i))


def final_completion(records, label):
    require(records[-1].get("completed") is True and not any(
        r.get("completed", False) for r in records[:-1]),
        label + ": exactly one final completion marker required")


def evaluate(directory):
    missing = [name for name in LOG_FILES + MANUAL_FILES
               if not (directory / name).is_file()]
    if missing:
        return 2, "NOT RUN: missing evidence: " + ", ".join(missing)
    try:
        logs = {name: read_log(directory / name) for name in LOG_FILES}
        for name in MANUAL_FILES:
            require((directory / name).stat().st_size > 0,
                    name + ": empty supporting evidence")
        summary = logs["boots.jsonl"]
        require(len(summary) == 20, "boots.jsonl must contain 20 boot summaries")
        ordered(summary, "boots.jsonl")
        cold = 0
        for number, record in enumerate(summary, 1):
            require(type(record.get("boot")) is int and record["boot"] == number,
                    "boots.jsonl: missing, duplicated or out-of-order boot ID")
            require(type(record.get("cold")) is bool and record.get("completed") is True,
                    "boots.jsonl: cold and completed flags required")
            cold += int(record["cold"])
            name = A_FILES[number-1]
            entries = logs[name]
            ordered(entries, name)
            final_completion(entries, name)
            for item in entries:
                require(type(item.get("boot")) is int and item["boot"] == number and
                        type(item.get("cold")) is bool and
                        item["cold"] == record["cold"], name + ": boot identity mismatch")
        require(cold == 10, "A series requires exactly 10 cold boots")
        soak = logs["B-soak.jsonl"]
        require(len(soak) >= 2, "B soak requires at least two samples")
        final_completion(soak, "B-soak.jsonl")
        ordered(soak, "B-soak.jsonl", MAX_GAP)
        wall = (timestamp(soak[-1]["timestamp"]) -
                timestamp(soak[0]["timestamp"])).total_seconds()
        mono = soak[-1]["monotonic"] - soak[0]["monotonic"]
        require(wall >= MIN_SECONDS and mono >= MIN_SECONDS,
                "B soak requires >=86400 seconds on both clocks")
    except (Invalid, OSError, UnicodeError, OverflowError) as exc:
        return 1, "FAIL: " + str(exc)
    return 0, ("PASS (normalized smoke evidence only): 20 boots / 10 cold; "
               "%d B samples, wall %.1fs, monotonic %.1fs; "
               "native 9/9 and Python 6/6 per record. "
               "Manual review, raw-log adapter, provenance and release gates remain required."
               % (len(soak), wall, mono))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--logs-dir", required=True, type=Path)
    parser.add_argument("--dry-run", action="store_true",
                        help="Accepted for compatibility; all runs are read-only")
    args = parser.parse_args()
    status, message = evaluate(args.logs_dir)
    print(message)
    return status


if __name__ == "__main__":
    sys.exit(main())
