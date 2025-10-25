#include "brute_force_worker.h"
#include "brute_force_attack.h"

#include <furi.h>
#include <furi_hal.h>

struct BruteForceWorker {
    FuriThread* thread;
    BruteForceWorkerState state;
    BruteForceWorkerCallback callback;
    void* callback_context;
    
    BruteForceAttack* attack;
    uint32_t attempts;
    bool should_stop;
    FuriMutex* mutex;
};

static int32_t brute_force_worker_thread(void* context) {
    BruteForceWorker* worker = context;
    
    FURI_LOG_I("BruteForce", "Worker thread started");
    
    while(!worker->should_stop) {
        furi_mutex_acquire(worker->mutex, FuriWaitForever);
        
        if(worker->state == BruteForceWorkerStateRunning) {
            // Execute attack
            bool success = brute_force_attack_execute(worker->attack);
            worker->attempts++;
            
            // Notify callback
            if(worker->callback) {
                worker->callback(worker->callback_context, worker->attempts, success);
            }
            
            if(success) {
                FURI_LOG_I("BruteForce", "Attack successful after %lu attempts", worker->attempts);
                worker->should_stop = true;
            }
        }
        
        furi_mutex_release(worker->mutex);
        
        // Small delay to prevent overwhelming the system
        furi_delay_ms(10);
    }
    
    FURI_LOG_I("BruteForce", "Worker thread stopped");
    return 0;
}

BruteForceWorker* brute_force_worker_alloc() {
    BruteForceWorker* worker = malloc(sizeof(BruteForceWorker));
    
    worker->thread = furi_thread_alloc();
    furi_thread_set_name(worker->thread, "BruteForceWorker");
    furi_thread_set_stack_size(worker->thread, 1024);
    furi_thread_set_callback(worker->thread, brute_force_worker_thread);
    furi_thread_set_context(worker->thread, worker);
    
    worker->state = BruteForceWorkerStateStopped;
    worker->callback = NULL;
    worker->callback_context = NULL;
    worker->attack = NULL;
    worker->attempts = 0;
    worker->should_stop = false;
    worker->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    
    return worker;
}

void brute_force_worker_free(BruteForceWorker* worker) {
    furi_assert(worker);
    
    brute_force_worker_stop(worker);
    
    furi_thread_free(worker->thread);
    furi_mutex_free(worker->mutex);
    
    free(worker);
}

void brute_force_worker_set_callback(BruteForceWorker* worker, BruteForceWorkerCallback callback, void* context) {
    furi_assert(worker);
    
    furi_mutex_acquire(worker->mutex, FuriWaitForever);
    worker->callback = callback;
    worker->callback_context = context;
    furi_mutex_release(worker->mutex);
}

bool brute_force_worker_start(BruteForceWorker* worker, BruteForceAttack* attack) {
    furi_assert(worker);
    furi_assert(attack);
    
    furi_mutex_acquire(worker->mutex, FuriWaitForever);
    
    if(worker->state != BruteForceWorkerStateStopped) {
        furi_mutex_release(worker->mutex);
        return false;
    }
    
    worker->attack = attack;
    worker->attempts = 0;
    worker->should_stop = false;
    worker->state = BruteForceWorkerStateRunning;
    
    furi_mutex_release(worker->mutex);
    
    furi_thread_start(worker->thread);
    return true;
}

void brute_force_worker_stop(BruteForceWorker* worker) {
    furi_assert(worker);
    
    furi_mutex_acquire(worker->mutex, FuriWaitForever);
    worker->should_stop = true;
    worker->state = BruteForceWorkerStateStopped;
    furi_mutex_release(worker->mutex);
    
    furi_thread_join(worker->thread);
}

void brute_force_worker_pause(BruteForceWorker* worker) {
    furi_assert(worker);
    
    furi_mutex_acquire(worker->mutex, FuriWaitForever);
    if(worker->state == BruteForceWorkerStateRunning) {
        worker->state = BruteForceWorkerStatePaused;
    }
    furi_mutex_release(worker->mutex);
}

void brute_force_worker_resume(BruteForceWorker* worker) {
    furi_assert(worker);
    
    furi_mutex_acquire(worker->mutex, FuriWaitForever);
    if(worker->state == BruteForceWorkerStatePaused) {
        worker->state = BruteForceWorkerStateRunning;
    }
    furi_mutex_release(worker->mutex);
}

BruteForceWorkerState brute_force_worker_get_state(BruteForceWorker* worker) {
    furi_assert(worker);
    
    BruteForceWorkerState state;
    furi_mutex_acquire(worker->mutex, FuriWaitForever);
    state = worker->state;
    furi_mutex_release(worker->mutex);
    
    return state;
}

uint32_t brute_force_worker_get_attempts(BruteForceWorker* worker) {
    furi_assert(worker);
    
    uint32_t attempts;
    furi_mutex_acquire(worker->mutex, FuriWaitForever);
    attempts = worker->attempts;
    furi_mutex_release(worker->mutex);
    
    return attempts;
}