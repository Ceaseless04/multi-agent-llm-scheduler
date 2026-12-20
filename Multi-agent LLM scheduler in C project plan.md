# Multi-agent LLM scheduler in C: project plan

Dec 12, 2026 · @Kris

## Goal

Build a scheduler in C on llama.cpp that keeps one interactive agent responsive while background agents share a 6 GB RTX 4050. It runs for about six months at 5 to 10 hours a week.

Proposed success targets, to revisit once the baseline exists:

- The slowest 1% of interactive requests get a first token at least 2× sooner than on stock llama-server under background load.
- Total tokens per second stays within 10% of stock llama-server.
- No background request waits indefinitely.

Out of scope for now: multiple GPUs, multiple models at once, and budget or usage accounting.

## Design

&#91;embedded content: scheduler architecture · 6 layers\]

Keep every `llama.h` call inside the engine wrapper, so scheduling policies can be tested without a model and API changes touch one file.

## Milestones

&#91;embedded content: project timeline · 5 milestones\]

The span is about 28 weeks, or 140 to 280 hours, with slack for holidays and coursework built into the first milestone.

## Benchmarks

Every result compares your scheduler with stock llama-server on the same model, total context size and llama.cpp commit. Leave its [host-memory prompt cache](https://github.com/ggml-org/llama.cpp/pull/16391) on, so the baseline is a fair one.

| Workload | What it simulates | Main measure |
| --- | --- | --- |
| Shared prefix | Several agents with the same long system prompt | Tokens recomputed per request |
| Background burst | Many low-priority requests arriving at once | Longest wait for any request |
| Interactive under load | One user typing while agents run | Time to first token, median and slowest 1% |
| Cache pressure | More active conversations than the GPU cache holds | Total tokens per second |

Replay the same request trace for every run, and log the model, flags and commit with each result.

## Risks and go/no-go points

The first gate is January 31: continue only if the baseline shows a stall or unfairness you can reproduce. Otherwise switch to a Linux CPU scheduler built on sched\_ext.

| Risk | Early check | Fallback |
| --- | --- | --- |
| Stock llama-server is already good enough | Baseline by January 31 | Switch projects |
| Moving KV cache between GPU and RAM costs more than recomputing | Time both in week two | Evict and recompute only |
| llama.cpp API changes under you | Pin one commit | Upgrade only between milestones |
| C request handling eats the schedule | Unix socket first | Skip HTTP until after release |
| Work or coursework takes the hours | Review hours at each milestone | Cut shared-prefix caching first |

## First two weeks

By December 27, you want two sequences decoding from your own C program and a measured cost for moving KV cache.

- [ ] Build llama.cpp as a shared library with CUDA and record the commit
- [ ] Choose a 4-bit model that leaves GPU memory free for several KV caches
- [ ] Load it from C and generate from one prompt
- [ ] Decode two sequences in one batch
- [ ] Time `llama_state_seq_get_data` and `llama_state_seq_set_data` on a 2,000-token sequence
- [ ] Compare that time with recomputing the same tokens
- [ ] Run stock llama-server with the same model and save its flags
- [ ] Start a benchmark log in the repository

## Sources

- [llama.cpp `llama.h`](https://huggingface.co/datasets/echodict/llama.cpp/blob/main/include/llama.h): public C interface (a mirror copy)
- [llama.cpp pull request 16391](https://github.com/ggml-org/llama.cpp/pull/16391): host-memory prompt caching in llama-server
- [Haskell bindings for llama.cpp](https://hackage-content.haskell.org/package/llama-cpp-hs-0.1.0.0/docs/Llama-Internal-Foreign-State.html): per-sequence state functions
