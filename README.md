# Verum — pure-C11 LLM inference engine with a recursive self-optimizing kernel loop

## What this is

Verum is a from-scratch C11 inference engine — 42,278 lines of C across 134 files — that loads GGUF models and generates text through a single binary, `verum-slice`, with custom GPU backends and a CPU fallback. No CUDA, no PyTorch, no third-party ML libraries: the loader, tokenizer, kernels, and compiler layer are all written for this project.

## Architecture

The inference pipeline:

**GGUF loader → dequantizers → tokenizer → KV cache → compiler layer (graph, fusion, specializer, scheduler, planner, autotuner, profiler) → GPU kernels (SPIR-V, PTX) + AVX2 CPU path → self-optimization loop**

Scope note on the compiler layer: its front end (lexer, parser, typechecker) and the graph, fusion, specializer, scheduler, planner, autotuner, and profiler stages run in the binary. Native machine-code emission is not yet implemented (`vbs_compile` reports "native emitters pending"), and the GPU backend's kernel emitter produces a structural shell with no body codegen, so it is not used for real dispatch — GPU dispatch uses the precompiled SPIR-V kernels shipped in the tree.

- **One binary, many modes:** `--inspect`, `--compile`, `--benchmark`, `--generate`, `--cpu`, `--dequant`, `--sample`, `--backends`, `--backend-test`, plus training/autonomy modes (`--learn`, `--train-adapter`, `--autotune`, `--autonomy`, `--loop`, `--fuse`, `--hotbench`).
- **Backend abstraction:** a single `vbs_backend_ops_t` interface covering the project's own from-scratch C11 GPU driver code under `src/driver/` (per-architecture encoders and shader assemblers for NVIDIA Turing, AMD RDNA2, Intel Alchemist), runtime-loaded (`dlopen`) Flint/Slate paths, an Onyx (Metal) path on macOS, and a CPU reference path with automatic fallback when no GPU driver is present.
- **Load-time dequantization:** weights stored as Q5_0/Q5_1, Q2_K–Q8_K, or BF16 are dequantized to Q8_0 once at load; F32/F16/Q4_0/Q4_1/Q8_0 run natively.
- **Tokenizer:** GPT-2-style byte-level BPE, written from scratch for this project, including chat special tokens.

## Self-optimization loop

The CPU hot path dispatches through a versioned kernel table. With `--loop`, Verum profiles the live generation session to find the hotspot kernel, compiles candidate variants with the system compiler, and benchmark-verifies each candidate in a forked child process — a crashing candidate kills only the child. A candidate is hot-swapped into the function-pointer table between tokens only when it is correct against the reference **and** measurably faster (≥2%); post-swap regressions roll back to the previous module. Every decision is written to a structured JSONL log ([`vbs-loop.jsonl`](./vbs-loop.jsonl), 278 events across 30 sessions in the shipped log).

Excerpt from the shipped log — one full session: baseline profile, hotspot detection, two candidates accepted and swapped in live, session summary:

```jsonl
{"ts_ms":1794951598676,"event":"loop_start","model":".verum-demo/tiny.gguf","prompt_tokens":3,"target_tokens":32,"max_iterations":2}
{"ts_ms":1794951609315,"event":"baseline","variant":"builtin-ref","q8_0_ns":208196.8,"q4_0_ns":565147.0,"q4_1_ns":535964.0,"f32_ns":683169.5,"f16_ns":4317670.2}
{"ts_ms":1794951609333,"event":"hotspot","hotspot":"q8_0","live_min_ns_per_token":1625529.0,"live_mean_ns_per_token":1694080.0}
{"ts_ms":1794951609333,"event":"candidate_start","iter":1,"candidate":"unroll4","hotspot":"q8_0"}
{"ts_ms":1794951612054,"event":"candidate_decision","iter":1,"candidate":"unroll4","decision":"accepted","candidate_ns":212356.5,"current_ns":245502.9,"speedup":1.156,"wins":7,"pairs":7,"swap_from":"builtin-ref","swap_to":"unroll4"}
{"ts_ms":1794951612071,"event":"live_ok","iter":1,"candidate":"unroll4","live_min_ns_per_token":1564417.0,"live_mean_ns_per_token":1899375.8}
{"ts_ms":1794951612085,"event":"candidate_start","iter":2,"candidate":"avx2","hotspot":"q8_0"}
{"ts_ms":1794951615199,"event":"candidate_decision","iter":2,"candidate":"avx2","decision":"accepted","candidate_ns":107419.3,"current_ns":176400.7,"speedup":1.642,"wins":7,"pairs":7,"swap_from":"unroll4","swap_to":"avx2"}
{"ts_ms":1794951615210,"event":"live_ok","iter":2,"candidate":"avx2","live_min_ns_per_token":982955.0,"live_mean_ns_per_token":1208330.8}
{"ts_ms":1794951615210,"event":"loop_end","iterations":2,"accepted":2,"rejected":0,"swaps":2,"rollbacks":0,"best_variant":"avx2","best_ns":107419.3,"hotspot":"q8_0","tokens_generated":32,"tokens_per_sec":5.4,"final_kernel":"avx2"}
```

## Performance

CPU path, measured 2027-01-02 (SmolLM2-360M-Instruct Q8_0, greedy decoding, single-threaded AVX2 path):

- **Decode: 9.0 tok/s** (median of 3 runs: 8.4 / 9.0 / 9.5)
- **Prefill: 10.4 tok/s** (117-token prompt)
- Peak RSS ~406–409 MiB

Head-to-head against llama.cpp (commit `87ef659`, same model, `llama-bench` pp117 / tg128), completed 2027-01-02: at 1 thread llama.cpp measured **prefill 82.19 ± 10.54 tok/s** and **decode 34.60 ± 2.47 tok/s** — about 3.8× Verum's decode speed under these conditions (at 4 threads: prefill 78.07 ± 11.38, decode 15.86 ± 3.66, a slowdown attributed to this shared VM's ~1.5 effective CPUs). Greedy output was **identical to Verum token-for-token over all 128 generated tokens**. Full methodology, environment, per-run numbers, and reproduction commands: [BENCHMARKS.md](./BENCHMARKS.md).

## Companion verification tools

Verum's self-optimizing loop does not grade its own homework. Two companion repos audit it from the outside:

- **[verum-verify](https://github.com/JamesMarcusAnderson/verum-verify)** — an independent auditor for the self-optimization decision log. It replays the JSONL event stream, reconstructs the variant state machine, and re-derives every promote / reject / rollback decision from the numbers in the log itself, using the acceptance gates exactly as written in `src/vbs_loop.c`.
- **[verum-tv](https://github.com/JamesMarcusAnderson/verum-tv)** — translation validation for the self-generated kernel variants. Instead of trusting the generator, it checks each generated kernel instance against its reference before the instance is trusted.

## Build & Run

```sh
make            # builds verum-slice (clang if available, else gcc/cc)
make test       # model-free self-checks + tiny-model regression test
./verum-slice --generate --tokenizer tokenizer.json --prompt "Hello" model.gguf
```

CMake is also supported (mainly for MSVC on Windows): `cmake -S . -B build && cmake --build build`.

## Test

`make test` runs the model-free self-checks (`--dequant`, `--sample`, `--backend-test` must print ALL PASS, including a GPU-loader-pointed-at-nothing run proving CPU fallback) and the `model_e2e_test` regression test (loader + dequantizer + CPU forward on a tiny synthetic model built in memory, covering Q8_K/Q4_K/Q6_K/Q5_K/Q5_0 load-time conversion). Verified 2027-01-02: **all model-free self-checks passed**.

CI (`.github/workflows/ci.yml`) runs on push/PR to `main`/`master`: Ubuntu gcc, Ubuntu clang, macOS clang, Windows cross-compile (MinGW + Wine run), and Windows native MSVC via CMake. CI verifies builds and self-checks; it does not run a benchmark.

## Key design decisions

- **Pure C11, zero vendor SDKs.** GPU backends are runtime-loaded, never link-locked; the engine builds and runs on machines with no GPU libraries installed.
- **Fork-and-benchmark isolation.** Candidate kernels are benchmark-verified in a forked child process, so a crashing or corrupting candidate kills only the child — the live generation session never executes an unverified kernel.
- **Empirical gates instead of proof.** A candidate is promoted only when it is correctness-checked against the reference and measurably faster (≥2%) in measured runs, and a post-swap regression rolls back to the previous module. The loop trusts measurements taken at runtime, not static claims about the code — and logs every decision so the gates can be re-audited from the log alone (see verum-verify).
- **Load-time dequantization trade-off.** Quantized weights are dequantized to Q8_0 once at load (measured ~10× faster than an F16 target in the author's testing, at reference-level logit accuracy) instead of paying conversion cost on every token.
- **Model-specialized fusion.** `--fuse` builds a fused FFN kernel with dimensions baked in as compile-time constants, caches the `.so` by model SHA-256 + machine fingerprint, and verifies it numerically against the reference path before use.

## Status & roadmap

- **CPU path: built, tested, and benchmarked** — see [BENCHMARKS.md](./BENCHMARKS.md) for the measured numbers and methodology.
- **Real-GPU execution is unverified.** The universal GPU path has so far been exercised only through the project's own driver code paths, not on GPU hardware; GPU performance numbers remain to be run on real GPUs.
- **llama.cpp head-to-head: complete.** Under the matched conditions in BENCHMARKS.md, llama.cpp is ~3.8× faster on decode than Verum's CPU reference path. Optimizing Verum's CPU path is the open work.
- The JIT specializer's in-exe compile step on Windows needs a MinGW compiler on PATH.
- LLM-authored kernel candidates are not yet done.

The author is open to senior/staff US roles with employer-financed relocation.

## License

MIT — see `LICENSE`.
