#pragma once

#include <furi.h>
#include <furi_hal.h>

#include "brute_force_attack.h"

typedef struct BruteForceWorker BruteForceWorker;

typedef enum {
    BruteForceWorkerStateStopped,
    BruteForceWorkerStateRunning,
    BruteForceWorkerStatePaused,
} BruteForceWorkerState;

typedef void (*BruteForceWorkerCallback)(void* context, uint32_t attempts, bool success);

BruteForceWorker* brute_force_worker_alloc();
void brute_force_worker_free(BruteForceWorker* worker);

void brute_force_worker_set_callback(BruteForceWorker* worker, BruteForceWorkerCallback callback, void* context);

bool brute_force_worker_start(BruteForceWorker* worker, BruteForceAttack* attack);
void brute_force_worker_stop(BruteForceWorker* worker);
void brute_force_worker_pause(BruteForceWorker* worker);
void brute_force_worker_resume(BruteForceWorker* worker);

BruteForceWorkerState brute_force_worker_get_state(BruteForceWorker* worker);
uint32_t brute_force_worker_get_attempts(BruteForceWorker* worker);