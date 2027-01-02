# Verum Benchmarks

Last updated: 2027-01-02

This file is the canonical source of truth for Verum's benchmark numbers.
Every number below was measured with the methodology described here, and
each entry names the exact environment and model it was measured on.

## Environment

| Item | Value |
|---|---|
| CPU | AMD EPYC 9D25, 4 vCPUs visible |
| RAM | ~7.8 GB total (shared VM — see Methodology) |
| GPU | None |
| OS | Linux, x86_64 |
| Compiler | gcc 13.3, invoked as `cc` by the Makefile |
| Verum build flags | `-std=c11 -Wall -Wextra -O3 -Iinclude -D_GNU_SOURCE -DVBS_ENABLE_FLINT=1 -DVBS_ENABLE_SLATE=1`, link `-ldl -lm -lpthread` (Makefile defaults; **no `-march=native`**) |

## Model

| Item | Value |
|---|---|
| Model | SmolLM2-360M-Instruct, Q8_0 GGUF |
| Source | https://huggingface.co/HuggingFaceTB/SmolLM2-360M-Instruct-GGUF (`smollm2-360m-instruct-q8_0.gguf`) |
| Size | 386,404,992 bytes |
| SHA-256 | `48ab3034d0dd401fbc721eb1df3217902fee7dab9078992d66431f09b7750201` |
| Tokenizer | `tokenizer.json` from https://huggingface.co/HuggingFaceTB/SmolLM2-360M-Instruct (BPE, vocab 49,152) |

The model is a true Llama-architecture GGUF, and Q8_0 runs natively in
Verum with no load-time conversion.

## CPU path results (single-threaded, AVX2)

Measured on the standalone `--cpu` path with greedy decoding.

| Metric | Result | Conditions |
|---|---|---|
| Decode | **9.0 tok/s** (median of 3 runs: 8.4 / 9.0 / 9.5) | Prompt "The capital of France is", 128 tokens generated |
| Prefill | **10.4 tok/s** | 117-token prompt, 64 tokens generated |
| Peak RSS | ~406–409 MiB | Across the three decode runs (405.9 / 409.2 / 409.4 MiB) |
| Model load | ~0.06–0.10 s | 0.061 / 0.104 / 0.069 s across runs |

Per-run decode detail (prompt "The capital of France is", 128 tokens):

| Run | Load | Decode | Peak RSS |
|---|---|---|---|
| 1 | 0.061 s | 8.4 tok/s | 405.9 MiB |
| 2 | 0.104 s | 9.0 tok/s | 409.2 MiB |
| 3 | 0.069 s | 9.5 tok/s | 409.4 MiB |

On the 117-token prompt run, decode measured 9.3 tok/s (64 tokens).
Prefill on this path processes the prompt token-by-token rather than
with a batched prefill pass, which is why prefill runs at roughly the
decode rate.

## vs. llama.cpp

| Model | Quant | Verum decode (tok/s) | llama.cpp decode (tok/s) | Verum commit | llama.cpp commit | Notes |
|---|---|---|---|---|---|---|

Comparison in progress.

## Methodology

- **Greedy decoding** throughout (temperature 0, Verum's default).
- **Single-threaded by design:** Verum's CPU reference path is
  single-threaded (see `src/vbs_hotpath.c`), so all figures above are
  single-thread numbers. Any future llama.cpp comparison must include a
  1-thread configuration to be apples-to-apples.
- **Median of 3 runs** for the headline decode figure.
- **Shared, memory-constrained VM:** the benchmark machine is a shared
  cell whose free RAM fluctuated between roughly 120 MB and 350 MB
  during the runs; wall-clock noise from other tenants is visible in an
  early prefill outlier. Absolute tok/s on a 360M model on this VM
  measures the scalar CPU path, not the engine's intended operating
  point, and will not transfer directly to real hardware or larger
  models.
- **No chat template:** Verum applies no chat template — the raw prompt
  goes straight to the tokenizer, so the Instruct model is effectively
  run as a base model. Output correctness was verified by inspection:
  "The capital of France is" → " Paris." followed by a repetition loop
  (standard small-model greedy behavior), and the 117-token prompt
  produced a coherent, on-topic continuation. No logits/perplexity
  cross-check against a reference engine has been run yet.
- **Engine path not measured here:** the `--benchmark` / `--generate`
  engine path sizes its KV cache from raw free RAM and refused to start
  in this environment (free RAM never exceeded the 384.6 MB model size).
  This is an environment limitation, not a crash; the standalone `--cpu`
  path has no such check and produced all numbers above.
- **Tests:** `make test` passes — all model-free self-checks passed
  (`--dequant`, `--sample`, `model_e2e_test`, and `--backend-test`,
  including a run with the GPU loader pointed at a nonexistent ICD
  proving CPU fallback).

## How to reproduce

Build (Makefile defaults, as measured):

```sh
make        # -> verum-slice, vbs-cpu, libvbs_hot_ref.so
make test   # model-free self-checks; all must print ALL PASS
```

Decode runs (run 3 times, take the median), with the model and tokenizer
from the Model section above:

```sh
./verum-slice --cpu --tokenizer tokenizer.json \
  --prompt "The capital of France is" --tokens 128 \
  smollm2-360m-instruct-q8_0.gguf
```

Prefill was measured with a 117-token prompt and 64 generated tokens
under the same `--cpu` invocation shape.
