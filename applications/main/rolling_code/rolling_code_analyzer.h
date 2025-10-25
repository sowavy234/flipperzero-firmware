#pragma once

#include <furi.h>

typedef struct RollingCodeAnalyzer RollingCodeAnalyzer;

typedef enum {
    RollingCodeAnalyzerStateStopped,
    RollingCodeAnalyzerStateRunning,
    RollingCodeAnalyzerStatePaused,
} RollingCodeAnalyzerState;

typedef struct {
    uint32_t code;
    uint32_t timestamp;
    uint8_t protocol;
} RollingCodeEntry;

typedef void (*RollingCodeAnalyzerCallback)(void* context, RollingCodeEntry* entry);

RollingCodeAnalyzer* rolling_code_analyzer_alloc();
void rolling_code_analyzer_free(RollingCodeAnalyzer* analyzer);

void rolling_code_analyzer_set_callback(RollingCodeAnalyzer* analyzer, RollingCodeAnalyzerCallback callback, void* context);

bool rolling_code_analyzer_start(RollingCodeAnalyzer* analyzer);
void rolling_code_analyzer_stop(RollingCodeAnalyzer* analyzer);
void rolling_code_analyzer_pause(RollingCodeAnalyzer* analyzer);
void rolling_code_analyzer_resume(RollingCodeAnalyzer* analyzer);

RollingCodeAnalyzerState rolling_code_analyzer_get_state(RollingCodeAnalyzer* analyzer);
uint32_t rolling_code_analyzer_get_captured_count(RollingCodeAnalyzer* analyzer);

bool rolling_code_analyzer_analyze_pattern(RollingCodeAnalyzer* analyzer, uint32_t* next_code);
bool rolling_code_analyzer_predict_next(RollingCodeAnalyzer* analyzer, uint32_t* prediction);