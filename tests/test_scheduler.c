#include "scheduler.h"

#include <stdio.h>

static int test_interactive_request_is_prioritized(void)
{
    const SchedulerConfig config = {
        .max_batch_sequences = 2,
        .max_background_wait_ticks = 3
    };
    Scheduler *scheduler = NULL;
    if (scheduler_create(&config, &scheduler) != SCHEDULER_OK) {
        fputs("FAIL: create scheduler for priority test\n", stderr);
        return 1;
    }

    const SchedulerRequest background = {
        .id = 1,
        .priority = SCHEDULER_PRIORITY_BACKGROUND,
        .prompt = "background"
    };
    const SchedulerRequest interactive = {
        .id = 2,
        .priority = SCHEDULER_PRIORITY_INTERACTIVE,
        .prompt = "interactive"
    };
    SchedulerRequest batch[2];
    size_t batch_count = 0;

    if (scheduler_submit(scheduler, &background) != SCHEDULER_OK ||
        scheduler_submit(scheduler, &interactive) != SCHEDULER_OK ||
        scheduler_next_batch(scheduler, batch, 2, &batch_count) != SCHEDULER_OK ||
        batch_count == 0 ||
        batch[0].id != interactive.id) {
        fputs("FAIL: interactive request should be scheduled first\n", stderr);
        return 1;
    }

    if (scheduler_destroy(&scheduler) != SCHEDULER_OK) {
        fputs("FAIL: destroy scheduler after priority test\n", stderr);
        return 1;
    }
    return 0;
}

static int test_background_request_is_not_starved(void)
{
    const SchedulerConfig config = {
        .max_batch_sequences = 1,
        .max_background_wait_ticks = 2
    };
    Scheduler *scheduler = NULL;
    if (scheduler_create(&config, &scheduler) != SCHEDULER_OK) {
        fputs("FAIL: create scheduler for starvation test\n", stderr);
        return 1;
    }

    const SchedulerRequest background = {
        .id = 10,
        .priority = SCHEDULER_PRIORITY_BACKGROUND,
        .prompt = "background"
    };
    if (scheduler_submit(scheduler, &background) != SCHEDULER_OK) {
        fputs("FAIL: queue background request\n", stderr);
        return 1;
    }

    for (uint64_t id = 11; id < 13; ++id) {
        const SchedulerRequest interactive = {
            .id = id,
            .priority = SCHEDULER_PRIORITY_INTERACTIVE,
            .prompt = "interactive"
        };
        SchedulerRequest batch[1];
        size_t batch_count = 0;
        if (scheduler_submit(scheduler, &interactive) != SCHEDULER_OK ||
            scheduler_next_batch(scheduler, batch, 1, &batch_count) !=
                SCHEDULER_OK) {
            fputs("FAIL: schedule request while checking starvation\n", stderr);
            return 1;
        }
        if (batch_count == 1 && batch[0].id == background.id) {
            if (scheduler_destroy(&scheduler) != SCHEDULER_OK) {
                fputs("FAIL: destroy scheduler after starvation test\n", stderr);
                return 1;
            }
            return 0;
        }
    }

    fputs("FAIL: background request should run within its wait limit\n", stderr);
    return 1;
}

int main(void)
{
    if (test_interactive_request_is_prioritized() != 0) {
        return 1;
    }
    return test_background_request_is_not_starved();
}
