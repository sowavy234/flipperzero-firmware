#pragma once

#include <furi.h>

typedef struct BruteForceIntegration BruteForceIntegration;

BruteForceIntegration* brute_force_integration_alloc();
void brute_force_integration_free(BruteForceIntegration* integration);

bool brute_force_integration_start(BruteForceIntegration* integration);
void brute_force_integration_stop(BruteForceIntegration* integration);
bool brute_force_integration_is_running(BruteForceIntegration* integration);

void brute_force_integration_set_callback(BruteForceIntegration* integration, 
                                         void (*callback)(void* context, bool success), 
                                         void* context);