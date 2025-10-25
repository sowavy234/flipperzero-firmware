#pragma once

#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>

typedef enum {
    UltimateFlipperSceneMain,
    UltimateFlipperSceneBruteForce,
    UltimateFlipperSceneRollingCode,
    UltimateFlipperSceneThemeSwitcher,
    UltimateFlipperSceneSettings,
} UltimateFlipperScene;

typedef enum {
    UltimateFlipperCustomEventBruteForceStarted,
    UltimateFlipperCustomEventBruteForceStopped,
    UltimateFlipperCustomEventRollingCodeStarted,
    UltimateFlipperCustomEventRollingCodeStopped,
    UltimateFlipperCustomEventThemeChanged,
} UltimateFlipperCustomEvent;

extern const SceneManagerHandlers ultimate_flipper_scene_handlers;

bool ultimate_flipper_scene_custom_event_callback(void* context, uint32_t event);
bool ultimate_flipper_scene_back_event_callback(void* context);