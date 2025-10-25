#pragma once

#include <furi.h>

typedef struct RollingCodeIntegration RollingCodeIntegration;

RollingCodeIntegration* rolling_code_integration_alloc();
void rolling_code_integration_free(RollingCodeIntegration* integration);

bool rolling_code_integration_start(RollingCodeIntegration* integration);
void rolling_code_integration_stop(RollingCodeIntegration* integration);
bool rolling_code_integration_is_running(RollingCodeIntegration* integration);

void rolling_code_integration_set_callback(RollingCodeIntegration* integration, 
                                          void (*callback)(void* context, uint32_t code), 
                                          void* context);