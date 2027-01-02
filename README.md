# Verum — pure-C11 LLM inference engine with a recursive self-optimizing kernel loop

Verum is a from-scratch C11 inference engine — 42,278 lines of C across 134 files — that loads GGUF models and generates text through a single binary, `verum-slice`, with custom GPU backends and a CPU fallback — no CUDA, no PyTorch, no third-party ML libraries.

## Companion verification tools

Verum's self-optimizing loop does not grade its own homework. Two companion repos audit it from the outside:

- **[verum-verify](https://github.com/JamesMarcusAnderson/verum-verify)** — an independent auditor for the self-optimization decision log. It replays the JSONL event stream, reconstructs the variant state machine, and re-derives every promote / reject / rollback decision from the numbers in the log itself, using the acceptance gates exactly as written in `src/vbs_loop.c`.
- **[verum-tv](https://github.com/JamesMarcusAnderson/verum-tv)** — translation validation for the self-generated kernel variants. Instead of trusting the generator, it checks each generated kernel instance against its reference before the instance is trusted.

## Architecture

- **One binary, many modes:** `--inspect`, `--compile`, `--benchmark`, `--generate`, `--cpu`, `--dequant`, `--sample`, `--backends`, `--backend-test`, plus training/autonomy modes (`--learn`, `--train-adapter`, `--autotune`, `--autonomy`, `--loop`, `--fuse`, `--hotbench`).
- **Backend abstraction:** a single `vbs_backend_ops_t` interface covering the project's own from-scratch C11 GPU driver code under `src/driver/` (per-architecture encoders and shader assemblers for NVIDIA Turing, AMD RDNA2, Intel Alchemist), runtime-loaded (`dlopen`) Flint/Slate paths, an Onyx (Metal) path on macOS, and a CPU reference path with automatic fallback when no GPU driver is present.
- **Compiler layer:** graph, fusion, specializer, scheduler, planner, autotuner, and profiler modules under `src/` and `include/`.
- **Tokenizer:** GPT-2-style byte-level BPE, verified token-for-token against the HuggingFace `tokenizers` reference, including chat special tokens.

## Architecture & Key Decisions

- **Pure C11, zero vendor SDKs.** GPU backends are runtime-loaded, never link-locked; the engine builds and runs on machines with no GPU libraries installed.
- **Recursive self-optimization (Phase D).** The CPU hot path dispatches through a versioned kernel table. `--loop` profiles the live generation session, compiles candidate kernels with the system compiler, benchmark-verifies each candidate in a forked child (a crashing candidate kills only the child), and hot-swaps it in only when it is correct AND measurably faster (≥2%). Post-swap regressions roll back to the previous module. Every decision is written to a structured JSONL log (`vbs-loop.jsonl`).
- **Model-specialized fusion.** `--fuse` builds a fused FFN kernel with dimensions baked in as compile-time constants, caches the `.so` by model SHA-256 + machine fingerprint, and verifies it numerically against the reference path before use.
- **Load-time dequantization trade-off.** Weights stored as Q5_0/Q5_1, Q2_K–Q8_K, or BF16 are dequantized to Q8_0 once at load (measured ~10× faster than an F16 target in the author's testing, at reference-level logit accuracy); F32/F16/Q4_0/Q4_1/Q8_0 run natively.

## Results / Benchmarks

**Not yet published.** No tokens/sec figures, hardware configuration, or comparison against a reference implementation (e.g. llama.cpp) are published in this repo yet.

<!-- PLACEHOLDER — fill only with measured numbers:
| Model | Quant | Hardware | Prompt tok/s | Gen tok/s | Baseline (llama.cpp) |
|---|---|---|---|---|---|
| TODO  | TODO  | TODO     | TODO         | TODO      | TODO                 |
Reproduction: ./verum-slice --benchmark [--tokens N] model.gguf
-->

## Build & Run

```sh
make            # builds verum-slice (clang if available, else gcc/cc)
make test       # model-free self-checks + tiny-model regression test
./verum-slice --generate --tokenizer tokenizer.json --prompt "Hello" model.gguf
```

CMake is also supported (mainly for MSVC on Windows): `cmake -S . -B build && cmake --build build`.

## Tests & CI

CI (`.github/workflows/ci.yml`) runs on push/PR to `main`/`master`: Ubuntu gcc, Ubuntu clang, macOS clang, Windows cross-compile (MinGW + Wine run), and Windows native MSVC via CMake. `make test` runs the model-free self-checks (`--dequant`, `--sample`, `--backend-test` must print ALL PASS, including a GPU-loader-pointed-at-nothing run proving CPU fallback) and the `model_e2e_test` regression test (loader + dequantizer + CPU forward on a tiny synthetic model built in memory, covering Q8_K/Q4_K/Q6_K/Q5_K/Q5_0 load-time conversion).

## Limitations & Next Steps

- **Real-GPU execution is unverified.** The universal GPU path has so far been exercised only through the project's own driver code paths, not on GPU hardware; GPU performance numbers remain to be run on real GPUs.
- CI verifies builds and self-checks; it does not run a benchmark.
- The JIT specializer's in-exe compile step on Windows needs a MinGW compiler on PATH.
- LLM-authored kernel candidates are not yet done.

The author is open to senior/staff US roles with employer-financed relocation.

## License

MIT — see `LICENSE`.
