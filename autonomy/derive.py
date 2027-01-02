#!/usr/bin/env python3
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def derived():
    files = 0
    lines = 0
    for dirpath, dirs, names in os.walk(ROOT):
        if ".git" in dirpath.split(os.sep):
            continue
        dirs[:] = [d for d in dirs if d != ".git"]
        for name in names:
            if name.endswith(".c") or name.endswith(".h"):
                files += 1
                with open(os.path.join(dirpath, name), "rb") as fh:
                    lines += fh.read().count(b"\n")
    events = 0
    sessions = 0
    with open(os.path.join(ROOT, "vbs-loop.jsonl")) as fh:
        for line in fh:
            if line.strip():
                events += 1
                if '"event":"loop_start"' in line.replace(" ", ""):
                    sessions += 1
    return {"files": files, "lines": lines, "events": events,
            "sessions": sessions}


def drifts():
    d = derived()
    with open(os.path.join(ROOT, "README.md")) as fh:
        readme = fh.read()
    out = []
    m = re.search(r"([\d,]+) lines of C across (\d+) files", readme)
    if not m or int(m.group(1).replace(",", "")) != d["lines"] \
            or int(m.group(2)) != d["files"]:
        out.append({"path": "README.md",
                    "old": m.group(0) if m else "",
                    "new": "%s lines of C across %d files"
                           % (format(d["lines"], ","), d["files"]),
                    "claim": "tree_size"})
    m = re.search(r"(\d+) events across (\d+) sessions", readme)
    if not m or int(m.group(1)) != d["events"] \
            or int(m.group(2)) != d["sessions"]:
        out.append({"path": "README.md",
                    "old": m.group(0) if m else "",
                    "new": "%d events across %d sessions"
                           % (d["events"], d["sessions"]),
                    "claim": "loop_log"})
    return out


def main():
    d = drifts()
    score = 1000 - 100 * len(d)
    if not os.path.isfile(os.path.join(ROOT, "AUTONOMY.md")):
        score -= 25
    if len(sys.argv) > 1 and sys.argv[1] == "--edits":
        print(json.dumps([e for e in d if e["old"]]))
    else:
        print(score)
    return 0


if __name__ == "__main__":
    sys.exit(main())
