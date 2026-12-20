#include "scheduler.h"

SchedulerStatus scheduler_create(
    const SchedulerConfig *config,
    Scheduler **out_scheduler
)
{
    (void)config;
    (void)out_scheduler;
    return SCHEDULER_ERR_NOT_IMPLEMENTED;
}

SchedulerStatus scheduler_submit(
    Scheduler *scheduler,
    const SchedulerRequest *request
)
{
    (void)scheduler;
    (void)request;
    return SCHEDULER_ERR_NOT_IMPLEMENTED;
}

SchedulerStatus scheduler_next_batch(
    Scheduler *scheduler,
    SchedulerRequest *out_requests,
    size_t capacity,
    size_t *out_count
)
{
    (void)scheduler;
    (void)out_requests;
    (void)capacity;
    (void)out_count;
    return SCHEDULER_ERR_NOT_IMPLEMENTED;
}

SchedulerStatus scheduler_destroy(Scheduler **scheduler)
{
    (void)scheduler;
    return SCHEDULER_ERR_NOT_IMPLEMENTED;
}
