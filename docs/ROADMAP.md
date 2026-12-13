# Operation Honey Bee — milestone roadmap

Operation Honey Bee coordinates the experimental continuation of the 32-bit Windows NT 5.0 environment. Phoenix is the engineering effort; Honey Bee tracks prerequisites, qualification and dependencies between milestones. SP5–SP10 are project milestone names, not official Microsoft service packs or the community's Unofficial SP5.1.

| Milestone | Scope | Current disposition |
| --- | --- | --- |
| SP5 | Reproducible compatibility baseline using separately obtained updates | Prerequisite tests and extended kernel first boot recorded; full qualification open |
| SP6 | Original native runtime, diagnostics, servicing, and SDK infrastructure | R6 developer preview; qualification and automated build checks |
| SP7 | Hardware and driver research, language tools, and web/runtime experiments | Separate research with initial language and web prototypes |
| SP8 | Communications, storage and cryptographic infrastructure | Planned; establish interfaces and feasibility first |
| SP9 | Deeper kernel, scheduling, memory and isolation research | Feasibility-gated; no commitment to modifying proprietary internals |
| SP10 | Integration of the qualified native platform and application environment | Long-term objective; depends on earlier gates |

See [current campaign status](STATUS.md) for the latest recorded evidence. SP5 is the immediate focus; later workstreams are preserved.

## Order of work

1. Finish the SP5 baseline with independently reproduced offline installations, pinned inputs, exact version checks, reboot and rollback evidence. See the [SP5 qualification record](sp5/QUALIFICATION.md).
2. Qualify SP6 without adding features. Keep original installation media and previous guest checkpoints intact.
3. Advance SP7 in separate research environments. Qualify individual tools before combining them; do not treat obsolete browser experiments as suitable for public web use.
4. Define SP8 interface, resource, failure and compatibility requirements before implementation. Evaluate dependencies and licenses.
5. Assess SP9 feasibility using documented interfaces and original research. Do not use leaked source or assume proprietary internals can be replaced safely.
6. Integrate only independently qualified components into SP10.

## Common release gates

- Identified source revision, reproducible build and checksum manifest.
- Documented input provenance, redistribution rights and dependency licenses.
- Two independent installations, twenty successful boots, rollback and recovery evidence.
- Single-processor and multiprocessor stress where applicable, resource measurements, and 24-hour endurance testing.
- Interrupted-write and durability checks for persistent storage changes.
- Explicit compatibility limits, open defects, and maintainer release approval.

A successful smoke test, a matching hash, or a development preview is not a complete service-pack qualification. All work is experimental, offline laboratory use only. Windows 2000 remains unsupported and insecure. Bring your own licensed Windows installation; no Microsoft media, keys, guest images or third-party patch binaries are distributed here.
