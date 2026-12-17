# Supplemental QA-010 soak evidence

This gate checks the raw guest serial and host-monitor logs from the separate,
offline MacBook Pro recovery overlay. It is **not** the original CleanQA A/B
qualification or a release verdict. No guest disk is opened or changed.

Run against a read-only snapshot of the run directory:

    python3 tools/qa010_soak_gate.py --run-dir /path/to/qa010-log-snapshot
    python3 -m unittest discover -s tests/sp5 -v

Exit 0: supplemental pass; exit 2: progress only (no final record);
exit 1: incomplete/malformed or failing log. A full pass requires both
guest clocks and both host clocks to cover 24 hours, successful native 9/9
and Python 6/6 outputs, contiguous samples, valid final PASS, and no guest
gap of 360 seconds or host gap of 120 seconds. Host and guest absolute
epochs are intentionally not compared because the guest RTC is offset.
The gate does not prove log authenticity, correlate individual serial
receipts to host ticks, qualify the original CleanQA B image, or address
the pending SP5 inventory and first-boot issues. Preserve original logs,
run media and checkpoint hashes separately; do not publish guest disks.
