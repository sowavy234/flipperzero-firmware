#pragma once

#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <notification/notification.h>

#include "rolling_code_analyzer.h"

typedef enum {
    RollingCodeViewMain,
} RollingCodeView;

typedef struct RollingCodeApp RollingCodeApp;

RollingCodeApp* rolling_code_app_alloc();
void rolling_code_app_free(RollingCodeApp* app);
int32_t rolling_code_app(void* p);