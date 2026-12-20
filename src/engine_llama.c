#include "engine.h"

EngineStatus engine_create(const EngineConfig *config, Engine **out_engine)
{
    (void)config;
    (void)out_engine;
    return ENGINE_ERR_NOT_IMPLEMENTED;
}

EngineStatus engine_decode_batch(
    Engine *engine,
    EngineSequence *sequences,
    size_t sequence_count
)
{
    (void)engine;
    (void)sequences;
    (void)sequence_count;
    return ENGINE_ERR_NOT_IMPLEMENTED;
}

EngineStatus engine_sequence_state_export(
    Engine *engine,
    uint64_t request_id,
    uint8_t *buffer,
    size_t buffer_capacity,
    size_t *out_size
)
{
    (void)engine;
    (void)request_id;
    (void)buffer;
    (void)buffer_capacity;
    (void)out_size;
    return ENGINE_ERR_NOT_IMPLEMENTED;
}

EngineStatus engine_sequence_state_import(
    Engine *engine,
    uint64_t request_id,
    const uint8_t *buffer,
    size_t buffer_size
)
{
    (void)engine;
    (void)request_id;
    (void)buffer;
    (void)buffer_size;
    return ENGINE_ERR_NOT_IMPLEMENTED;
}

EngineStatus engine_destroy(Engine **engine)
{
    (void)engine;
    return ENGINE_ERR_NOT_IMPLEMENTED;
}
