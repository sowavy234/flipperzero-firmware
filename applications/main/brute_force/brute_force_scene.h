#pragma once

#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>

typedef enum {
    BruteForceSceneMain,
    BruteForceSceneAttack,
    BruteForceSceneSettings,
    BruteForceSceneResults,
} BruteForceScene;

typedef enum {
    BruteForceCustomEventAttackStarted,
    BruteForceCustomEventAttackStopped,
    BruteForceCustomEventAttackComplete,
    BruteForceCustomEventAttackError,
} BruteForceCustomEvent;

extern const SceneManagerHandlers brute_force_scene_handlers;

bool brute_force_scene_custom_event_callback(void* context, uint32_t event);
bool brute_force_scene_back_event_callback(void* context);