#include "rolling_code_analyzer.h"

#include <furi.h>
#include <furi_hal.h>
#include <string.h>

#define MAX_ROLLING_CODES 1000
#define PATTERN_ANALYSIS_THRESHOLD 10

struct RollingCodeAnalyzer {
    FuriThread* thread;
    RollingCodeAnalyzerState state;
    RollingCodeAnalyzerCallback callback;
    void* callback_context;
    
    RollingCodeEntry* codes;
    uint32_t code_count;
    uint32_t max_codes;
    
    bool should_stop;
    FuriMutex* mutex;
    
    // Pattern analysis
    uint32_t last_code;
    uint32_t code_difference;
    bool pattern_detected;
    uint32_t pattern_base;
    uint32_t pattern_increment;
};

static int32_t rolling_code_analyzer_thread(void* context) {
    RollingCodeAnalyzer* analyzer = context;
    
    FURI_LOG_I("RollingCode", "Analyzer thread started");
    
    while(!analyzer->should_stop) {
        furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
        
        if(analyzer->state == RollingCodeAnalyzerStateRunning) {
            // Simulate capturing rolling codes
            // In a real implementation, this would interface with the actual protocol stacks
            
            RollingCodeEntry entry = {
                .code = furi_get_tick() + (analyzer->code_count * 12345),
                .timestamp = furi_get_tick(),
                .protocol = 0
            };
            
            // Add to captured codes
            if(analyzer->code_count < analyzer->max_codes) {
                analyzer->codes[analyzer->code_count] = entry;
                analyzer->code_count++;
                
                // Notify callback
                if(analyzer->callback) {
                    analyzer->callback(analyzer->callback_context, &entry);
                }
                
                // Analyze pattern
                if(analyzer->code_count >= PATTERN_ANALYSIS_THRESHOLD) {
                    rolling_code_analyzer_analyze_pattern(analyzer, NULL);
                }
            }
        }
        
        furi_mutex_release(analyzer->mutex);
        
        // Capture interval
        furi_delay_ms(1000);
    }
    
    FURI_LOG_I("RollingCode", "Analyzer thread stopped");
    return 0;
}

RollingCodeAnalyzer* rolling_code_analyzer_alloc() {
    RollingCodeAnalyzer* analyzer = malloc(sizeof(RollingCodeAnalyzer));
    
    analyzer->thread = furi_thread_alloc();
    furi_thread_set_name(analyzer->thread, "RollingCodeAnalyzer");
    furi_thread_set_stack_size(analyzer->thread, 1024);
    furi_thread_set_callback(analyzer->thread, rolling_code_analyzer_thread);
    furi_thread_set_context(analyzer->thread, analyzer);
    
    analyzer->state = RollingCodeAnalyzerStateStopped;
    analyzer->callback = NULL;
    analyzer->callback_context = NULL;
    
    analyzer->max_codes = MAX_ROLLING_CODES;
    analyzer->codes = malloc(sizeof(RollingCodeEntry) * analyzer->max_codes);
    analyzer->code_count = 0;
    
    analyzer->should_stop = false;
    analyzer->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    
    analyzer->last_code = 0;
    analyzer->code_difference = 0;
    analyzer->pattern_detected = false;
    analyzer->pattern_base = 0;
    analyzer->pattern_increment = 0;
    
    return analyzer;
}

void rolling_code_analyzer_free(RollingCodeAnalyzer* analyzer) {
    furi_assert(analyzer);
    
    rolling_code_analyzer_stop(analyzer);
    
    furi_thread_free(analyzer->thread);
    furi_mutex_free(analyzer->mutex);
    free(analyzer->codes);
    
    free(analyzer);
}

void rolling_code_analyzer_set_callback(RollingCodeAnalyzer* analyzer, RollingCodeAnalyzerCallback callback, void* context) {
    furi_assert(analyzer);
    
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    analyzer->callback = callback;
    analyzer->callback_context = context;
    furi_mutex_release(analyzer->mutex);
}

bool rolling_code_analyzer_start(RollingCodeAnalyzer* analyzer) {
    furi_assert(analyzer);
    
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    
    if(analyzer->state != RollingCodeAnalyzerStateStopped) {
        furi_mutex_release(analyzer->mutex);
        return false;
    }
    
    analyzer->should_stop = false;
    analyzer->state = RollingCodeAnalyzerStateRunning;
    analyzer->code_count = 0;
    
    furi_mutex_release(analyzer->mutex);
    
    furi_thread_start(analyzer->thread);
    return true;
}

void rolling_code_analyzer_stop(RollingCodeAnalyzer* analyzer) {
    furi_assert(analyzer);
    
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    analyzer->should_stop = true;
    analyzer->state = RollingCodeAnalyzerStateStopped;
    furi_mutex_release(analyzer->mutex);
    
    furi_thread_join(analyzer->thread);
}

void rolling_code_analyzer_pause(RollingCodeAnalyzer* analyzer) {
    furi_assert(analyzer);
    
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    if(analyzer->state == RollingCodeAnalyzerStateRunning) {
        analyzer->state = RollingCodeAnalyzerStatePaused;
    }
    furi_mutex_release(analyzer->mutex);
}

void rolling_code_analyzer_resume(RollingCodeAnalyzer* analyzer) {
    furi_assert(analyzer);
    
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    if(analyzer->state == RollingCodeAnalyzerStatePaused) {
        analyzer->state = RollingCodeAnalyzerStateRunning;
    }
    furi_mutex_release(analyzer->mutex);
}

RollingCodeAnalyzerState rolling_code_analyzer_get_state(RollingCodeAnalyzer* analyzer) {
    furi_assert(analyzer);
    
    RollingCodeAnalyzerState state;
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    state = analyzer->state;
    furi_mutex_release(analyzer->mutex);
    
    return state;
}

uint32_t rolling_code_analyzer_get_captured_count(RollingCodeAnalyzer* analyzer) {
    furi_assert(analyzer);
    
    uint32_t count;
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    count = analyzer->code_count;
    furi_mutex_release(analyzer->mutex);
    
    return count;
}

bool rolling_code_analyzer_analyze_pattern(RollingCodeAnalyzer* analyzer, uint32_t* next_code) {
    furi_assert(analyzer);
    
    if(analyzer->code_count < 3) {
        return false;
    }
    
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    
    // Simple pattern analysis - look for consistent differences
    uint32_t diff1 = analyzer->codes[analyzer->code_count - 1].code - analyzer->codes[analyzer->code_count - 2].code;
    uint32_t diff2 = analyzer->codes[analyzer->code_count - 2].code - analyzer->codes[analyzer->code_count - 3].code;
    
    if(diff1 == diff2) {
        analyzer->pattern_detected = true;
        analyzer->pattern_increment = diff1;
        analyzer->pattern_base = analyzer->codes[analyzer->code_count - 1].code;
        
        if(next_code) {
            *next_code = analyzer->pattern_base + analyzer->pattern_increment;
        }
        
        FURI_LOG_I("RollingCode", "Pattern detected: increment %lu", analyzer->pattern_increment);
    }
    
    furi_mutex_release(analyzer->mutex);
    
    return analyzer->pattern_detected;
}

bool rolling_code_analyzer_predict_next(RollingCodeAnalyzer* analyzer, uint32_t* prediction) {
    furi_assert(analyzer);
    furi_assert(prediction);
    
    if(!analyzer->pattern_detected) {
        return false;
    }
    
    furi_mutex_acquire(analyzer->mutex, FuriWaitForever);
    *prediction = analyzer->pattern_base + analyzer->pattern_increment;
    furi_mutex_release(analyzer->mutex);
    
    return true;
}