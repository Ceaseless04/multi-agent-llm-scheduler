# ADR 0001: Keep the llama.cpp boundary inside the engine wrapper

- Status: Accepted
- Date: 2026-12-20

## Context

The scheduler should be testable without loading a model, while llama.cpp APIs
may change between pinned releases.

## Decision

Keep all `llama.h` calls inside `src/engine_llama.c`. The scheduler depends only
on the engine interface in `include/engine.h`.

## Consequences

Scheduling policy tests can run without a GPU or llama.cpp installation.
Updating llama.cpp should be localized to the engine wrapper, at the cost of
maintaining an adapter between scheduler requests and llama.cpp sequences.
