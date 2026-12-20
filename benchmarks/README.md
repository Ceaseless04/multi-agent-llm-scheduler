# Benchmark notes

Compare against stock `llama-server` using the same model, total context size,
request trace, and `llama.cpp` commit. Keep its host-memory prompt cache enabled.
Record the server flags and environment with each run.

Track at least:

- Shared prefix: tokens recomputed per request
- Background burst: longest wait for a background request
- Interactive under load: median and slowest 1% time to first token
- Cache pressure: total tokens per second

Fill in `results.csv` as baseline and scheduler runs become available.
