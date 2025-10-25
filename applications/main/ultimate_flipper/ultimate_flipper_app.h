#pragma once

#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <notification/notification.h>

#include "integrations/brute_force_integration.h"
#include "integrations/rolling_code_integration.h"
#include "integrations/theme_integration.h"

typedef enum {
    UltimateFlipperViewMain,
} UltimateFlipperView;

typedef struct UltimateFlipperApp UltimateFlipperApp;

UltimateFlipperApp* ultimate_flipper_app_alloc();
void ultimate_flipper_app_free(UltimateFlipperApp* app);
int32_t ultimate_flipper_app(void* p);