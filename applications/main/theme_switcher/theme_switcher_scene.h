#pragma once

#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>

typedef enum {
    ThemeSwitcherSceneMain,
    ThemeSwitcherScenePreview,
    ThemeSwitcherSceneSettings,
} ThemeSwitcherScene;

typedef enum {
    ThemeSwitcherCustomEventThemeChanged,
    ThemeSwitcherCustomEventPreview,
    ThemeSwitcherCustomEventSettings,
} ThemeSwitcherCustomEvent;

extern const SceneManagerHandlers theme_switcher_scene_handlers;

bool theme_switcher_scene_custom_event_callback(void* context, uint32_t event);
bool theme_switcher_scene_back_event_callback(void* context);