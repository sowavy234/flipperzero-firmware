#include "rolling_code_integration.h"

#include <furi.h>
#include <furi_hal.h>

struct RollingCodeIntegration {
    FuriThread* thread;
    bool is_running;
    void (*callback)(void* context, uint32_t code);
    void* callback_context;
    FuriMutex* mutex;
};

static int32_t rolling_code_integration_thread(void* context) {
    RollingCodeIntegration* integration = context;
    
    FURI_LOG_I("RollingCodeIntegration", "Starting rolling code analysis");
    
    uint32_t code = 0;
    
    // Simulate rolling code analysis
    while(integration->is_running) {
        code += 12345; // Simulate rolling code increment
        
        furi_mutex_acquire(integration->mutex, FuriWaitForever);
        if(integration->callback) {
            integration->callback(integration->callback_context, code);
        }
        furi_mutex_release(integration->mutex);
        
        furi_delay_ms(500);
    }
    
    FURI_LOG_I("RollingCodeIntegration", "Rolling code analysis stopped");
    return 0;
}

RollingCodeIntegration* rolling_code_integration_alloc() {
    RollingCodeIntegration* integration = malloc(sizeof(RollingCodeIntegration));
    
    integration->thread = furi_thread_alloc();
    furi_thread_set_name(integration->thread, "RollingCodeIntegration");
    furi_thread_set_stack_size(integration->thread, 1024);
    furi_thread_set_callback(integration->thread, rolling_code_integration_thread);
    furi_thread_set_context(integration->thread, integration);
    
    integration->is_running = false;
    integration->callback = NULL;
    integration->callback_context = NULL;
    integration->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    
    return integration;
}

void rolling_code_integration_free(RollingCodeIntegration* integration) {
    furi_assert(integration);
    
    rolling_code_integration_stop(integration);
    
    furi_thread_free(integration->thread);
    furi_mutex_free(integration->mutex);
    
    free(integration);
}

bool rolling_code_integration_start(RollingCodeIntegration* integration) {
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

void rolling_code_integration_stop(RollingCodeIntegration* integration) {
    furi_assert(integration);
    
    furi_mutex_acquire(integration->mutex, FuriWaitForever);
    integration->is_running = false;
    furi_mutex_release(integration->mutex);
    
    furi_thread_join(integration->thread);
}

bool rolling_code_integration_is_running(RollingCodeIntegration* integration) {
    furi_assert(integration);
    
    bool running;
    furi_mutex_acquire(integration->mutex, FuriWaitForever);
    running = integration->is_running;
    furi_mutex_release(integration->mutex);
    
    return running;
}

void rolling_code_integration_set_callback(RollingCodeIntegration* integration, 
                                          void (*callback)(void* context, uint32_t code), 
                                          void* context) {
    furi_assert(integration);
    
    furi_mutex_acquire(integration->mutex, FuriWaitForever);
    integration->callback = callback;
    integration->callback_context = context;
    furi_mutex_release(integration->mutex);
}