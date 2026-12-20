# Multi-agent LLM scheduler

A C scheduler experiment for keeping one interactive agent responsive while
background agents share a single 6 GB RTX 4050 running `llama.cpp`.

The project brief and initial success targets are in
[Multi-agent LLM scheduler in C project plan.md](Multi-agent%20LLM%20scheduler%20in%20C%20project%20plan.md).

## Status

This repository is a learning scaffold. Public interfaces, build wiring, and
behavioral tests are in place; the scheduler and `llama.cpp` engine functions
are intentionally unimplemented. The tests are expected to fail until those
functions are implemented.

## Layout

- `include/` — public scheduler and engine interfaces
- `src/scheduler.c` — scheduling policy stubs
- `src/engine_llama.c` — the only module that should call `llama.h`
- `tests/` — starter behavioral tests for priority and starvation prevention
- `benchmarks/` — benchmark metadata template and comparison notes
- `docs/adr/` — architecture decision record

## Build

Requires CMake 3.20+ and a C11 compiler. The scaffold builds without downloading
or linking `llama.cpp`; add that dependency when implementing the engine.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

`ctest` is expected to report a failure while the scheduler stubs remain
unimplemented.

## Benchmarking

Use the same model, total context size, request trace, and `llama.cpp` commit for
the stock `llama-server` baseline and this scheduler. Keep the host-memory prompt
cache enabled for the baseline. Record the model, flags, commit, workload, and
measurements in `benchmarks/results.csv`.

## License

The project uses the MIT License with an additional “NO CLAUDE” restriction.
That restriction makes this a custom license, not the unmodified standard MIT
License.
