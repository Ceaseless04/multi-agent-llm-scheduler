#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stddef.h>
#include <stdint.h>

typedef struct Scheduler Scheduler;

typedef enum {
    SCHEDULER_PRIORITY_INTERACTIVE = 0,
    SCHEDULER_PRIORITY_BACKGROUND
} SchedulerPriority;

typedef enum {
    SCHEDULER_OK = 0,
    SCHEDULER_ERR_INVALID_ARGUMENT,
    SCHEDULER_ERR_NOT_IMPLEMENTED
} SchedulerStatus;

typedef struct {
    size_t max_batch_sequences;
    size_t max_background_wait_ticks;
} SchedulerConfig;

typedef struct {
    uint64_t id;
    SchedulerPriority priority;
    const char *prompt;
} SchedulerRequest;

SchedulerStatus scheduler_create(
    const SchedulerConfig *config,
    Scheduler **out_scheduler
);
SchedulerStatus scheduler_submit(
    Scheduler *scheduler,
    const SchedulerRequest *request
);
SchedulerStatus scheduler_next_batch(
    Scheduler *scheduler,
    SchedulerRequest *out_requests,
    size_t capacity,
    size_t *out_count
);
SchedulerStatus scheduler_destroy(Scheduler **scheduler);

#endif
