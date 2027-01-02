# Autonomy

Status: SPEC-ONLY. The harness below is installed and its gate verifies,
but no first-run trace is claimed and the loop is not run.

This repository behaves as a self-autonomous recursive function.

f(state): candidate edits to the editable surface (README.md, src/,
include/, AUTONOMY.md) are generated from re-derived evidence and staged
fixtures, applied in an isolated copy, and promoted only when the gate
passes and the health score improves. The loop then recurses on the
promoted state. The engine already carries this pattern natively: its
--loop mode profiles the live session, compiles candidate kernel
variants, benchmark-verifies each in a forked child, hot-swaps only on a
correct-and-faster verdict, and rolls back on regression, logging every
decision to vbs-loop.jsonl (278 events across 30 sessions in the shipped
log).

Gate: autonomy/gate.py verifies the protected-set hashes pinned in
autonomy/protected.sha256, then runs the full suite (make test: the
binaries' --dequant, --sample, and model self-tests).

Protected set: autonomy/protected.txt — the Makefile, the shipped loop
log and best-state record, the gate, the metric (autonomy/derive.py),
the configuration, and the fixtures. A candidate touching any protected
path is rejected before evaluation. The loop may edit its own optimizer
(autonomy/loop.py); a self-edit is promoted only if the edited loop still
judges the fixtures correctly (good passes, bad is rejected, protected
is rejected before evaluation) and the gate passes.

Why SPEC-ONLY: the bad-fixture rule cannot be satisfied here. make test
loads no editable file — it runs the compiled binaries' built-in
self-tests — so no editable-file defect exists that the suite provably
catches at the file level, and a fixture that cannot fail proves
nothing. No bad fixture is staged and no trace is claimed. The loop
becomes runnable when a file-level test surface exists.

Base case: a generation with no verified improvement, the generation
cap, or the wall-clock cap in autonomy/config.json.

Grounding: adjustments are justified only by re-derivation from this
repo's own evidence — the tree itself (134 .c/.h files, 42,278 lines)
and the shipped decision log (vbs-loop.jsonl) are the spec; console
output of the suite is verified against them. No unverified external
value is an input.

Log: autonomy/log.jsonl, append-only — every candidate, verdict, gate
result, and metric. Entry point: make autonomy
