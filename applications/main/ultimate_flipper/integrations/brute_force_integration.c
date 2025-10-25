#include "brute_force_integration.h"

#include <furi.h>
#include <furi_hal.h>

struct BruteForceIntegration {
    FuriThread* thread;
    bool is_running;
    void (*callback)(void* context, bool success);
    void* callback_context;
    FuriMutex* mutex;
};

static int32_t brute_force_integration_thread(void* context) {
    BruteForceIntegration* integration = context;
    
    FURI_LOG_I("BruteForceIntegration", "Starting brute force attack");
    
    // Simulate brute force attack
    for(int i = 0; i < 100 && integration->is_running; i++) {
        furi_delay_ms(100);
        
        // Simulate success after some attempts
        if(i == 50) {
            furi_mutex_acquire(integration->mutex, FuriWaitForever);
            if(integration->callback) {
                integration->callback(integration->callback_context, true);
            }
            furi_mutex_release(integration->mutex);
            break;
        }
    }
    
    FURI_LOG_I("BruteForceIntegration", "Brute force attack completed");
    return 0;
}

BruteForceIntegration* brute_force_integration_alloc() {
    BruteForceIntegration* integration = malloc(sizeof(BruteForceIntegration));
    
    integration->thread = furi_thread_alloc();
    furi_thread_set_name(integration->thread, "BruteForceIntegration");
    furi_thread_set_stack_size(integration->thread, 1024);
    furi_thread_set_callback(integration->thread, brute_force_integration_thread);
    furi_thread_set_context(integration->thread, integration);
    
    integration->is_running = false;
    integration->callback = NULL;
    integration->callback_context = NULL;
    integration->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    
    return integration;
}

void brute_force_integration_free(BruteForceIntegration* integration) {
    furi_assert(integration);
    
    brute_force_integration_stop(integration);
    
    furi_thread_free(integration->thread);
    furi_mutex_free(integration->mutex);
    
    free(integration);
}

bool brute_force_integration_start(BruteForceIntegration* integration) {
    furi_assert(integration);
    
    furi_mutex_acquire(integration->mutex, FuriWaitForever);
    
    if(integration->is_running) {
        furi_mutex_release(integration->mutex);
        return false;
    }
    
    integration->is_running = true;
    furi_mutex_release(integration->mutex);
    
    furi_thread_start(integration->thread);
    return true;
}

void brute_force_integration_stop(BruteForceIntegration* integration) {
    furi_assert(integration);
    
    furi_mutex_acquire(integration->mutex, FuriWaitForever);
    integration->is_running = false;
    furi_mutex_release(integration->mutex);
    
    furi_thread_join(integration->thread);
}

bool brute_force_integration_is_running(BruteForceIntegration* integration) {
    furi_assert(integration);
    
    bool running;
    furi_mutex_acquire(integration->mutex, FuriWaitForever);
    running = integration->is_running;
    furi_mutex_release(integration->mutex);
    
    return running;
}

void brute_force_integration_set_callback(BruteForceIntegration* integration, 
                                         void (*callback)(void* context, bool success), 
                                         void* context) {
    furi_assert(integration);
    
    furi_mutex_acquire(integration->mutex, FuriWaitForever);
    integration->callback = callback;
    integration->callback_context = context;
    furi_mutex_release(integration->mutex);
}