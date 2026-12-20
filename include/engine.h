#ifndef ENGINE_H
#define ENGINE_H

#include <stddef.h>
#include <stdint.h>

typedef struct Engine Engine;

typedef enum {
    ENGINE_OK = 0,
    ENGINE_ERR_INVALID_ARGUMENT,
    ENGINE_ERR_NOT_IMPLEMENTED
} EngineStatus;

typedef struct {
    const char *model_path;
    size_t context_tokens;
    size_t batch_sequences;
} EngineConfig;

typedef struct {
    uint64_t request_id;
    const int32_t *input_tokens;
    size_t input_count;
    int32_t *output_tokens;
    size_t output_capacity;
    size_t output_count;
} EngineSequence;

EngineStatus engine_create(const EngineConfig *config, Engine **out_engine);
EngineStatus engine_decode_batch(
    Engine *engine,
    EngineSequence *sequences,
    size_t sequence_count
);
EngineStatus engine_sequence_state_export(
    Engine *engine,
    uint64_t request_id,
    uint8_t *buffer,
    size_t buffer_capacity,
    size_t *out_size
);
EngineStatus engine_sequence_state_import(
    Engine *engine,
    uint64_t request_id,
    const uint8_t *buffer,
    size_t buffer_size
);
EngineStatus engine_destroy(Engine **engine);

#endif
