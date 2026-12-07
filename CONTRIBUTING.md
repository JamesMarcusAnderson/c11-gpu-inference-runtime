# Contributing to Verum

Verum (Verum-Bespoke-Singularity) is a pure-C11 LLM inference engine:
no dependencies beyond the C standard library and the platform SDKs it
dlopens at runtime. Contributions are welcome — bug reports, patches,
ports, and backend work.

## Build

The Makefile is the primary build:

    make            # builds verum-slice, vbs-cpu, libvbs_hot_ref.so
    make test       # model-free self-checks (no model file, no GPU)
    make test-d     # Phase D end-to-end demo (needs python3 + objcopy)
    make mingw      # Windows cross-compile (mingw-w64)
    make clean

CMake is supported as the alternative build, and is the route for
native Windows/MSVC builds:

    cmake -S . -B build && cmake --build build

See `PORTABLE.md` for the platform matrix and porting notes.

## Ground rules

- **Pure C11.** The engine is C11 throughout (`-std=c11 -Wall -Wextra`);
  keep new code warning-clean under both gcc and clang.
- **No new dependencies.** GPU backends (CUDA/HIP/Metal/Vulkan) are
  dlopen'd at runtime; the build must never require a GPU, a vendor
  SDK, or vendor headers.
- **The canonical backend interface is `include/vbs_backend.h`.**
  Backends implement that interface; platform differences live in
  `include/vbs_port.h`.
- **Tests must pass.** Run `make test` before submitting — it is the
  same self-check suite CI runs (dequantizer, sampler, backend, and
  end-to-end loader checks, plus a CPU-fallback proof). If you touch a
  backend, also run `make test-d` where your platform allows.
- **Original code only.** Verum is written from scratch; do not paste
  code from other engines or projects.

## Pull requests

- One topic per PR, with a short description of what changed and why.
- State the platform(s) and compiler(s) you built and tested on.
- If behavior changes, update `CHANGELOG.md` and the README sections
  that describe it.

Questions: jamesmarcusanderson@protonmail.com
