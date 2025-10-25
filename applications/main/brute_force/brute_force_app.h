#pragma once

#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <notification/notification.h>

#include "brute_force_worker.h"
#include "brute_force_attack.h"

typedef enum {
    BruteForceViewMain,
} BruteForceView;

typedef struct BruteForceApp BruteForceApp;

BruteForceApp* brute_force_app_alloc();
void brute_force_app_free(BruteForceApp* app);
int32_t brute_force_app(void* p);