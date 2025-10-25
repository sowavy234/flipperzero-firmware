#include "theme_switcher_scene.h"
#include "theme_switcher_app.h"
#include "theme_manager.h"

#include <furi.h>

bool theme_switcher_scene_custom_event_callback(void* context, uint32_t event) {
    ThemeSwitcherApp* app = context;
    return scene_manager_handle_custom_event(app->scene_manager, event);
}

bool theme_switcher_scene_back_event_callback(void* context) {
    ThemeSwitcherApp* app = context;
    return scene_manager_handle_back_event(app->scene_manager);
}

// Main scene
static void theme_switcher_scene_main_on_enter(void* context) {
    ThemeSwitcherApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, ThemeSwitcherViewMain);
}

static bool theme_switcher_scene_main_on_event(void* context, SceneManagerEvent event) {
    ThemeSwitcherApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case ThemeSwitcherCustomEventThemeChanged:
            // Theme was changed, refresh display
            consumed = true;
            break;
        case ThemeSwitcherCustomEventPreview:
            scene_manager_next_scene(app->scene_manager, ThemeSwitcherScenePreview);
            consumed = true;
            break;
        case ThemeSwitcherCustomEventSettings:
            scene_manager_next_scene(app->scene_manager, ThemeSwitcherSceneSettings);
            consumed = true;
            break;
        }
        break;
    default:
        break;
    }
    
    return consumed;
}

static void theme_switcher_scene_main_on_exit(void* context) {
    UNUSED(context);
}

// Preview scene
static void theme_switcher_scene_preview_on_enter(void* context) {
    ThemeSwitcherApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, ThemeSwitcherViewMain);
}

static bool theme_switcher_scene_preview_on_event(void* context, SceneManagerEvent event) {
    ThemeSwitcherApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case ThemeSwitcherCustomEventThemeChanged:
            scene_manager_previous_scene(app->scene_manager);
            consumed = true;
            break;
        }
        break;
    default:
        break;
    }
    
    return consumed;
}

static void theme_switcher_scene_preview_on_exit(void* context) {
    UNUSED(context);
}

// Settings scene
static void theme_switcher_scene_settings_on_enter(void* context) {
    ThemeSwitcherApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, ThemeSwitcherViewMain);
}

static bool theme_switcher_scene_settings_on_event(void* context, SceneManagerEvent event) {
    ThemeSwitcherApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case ThemeSwitcherCustomEventThemeChanged:
            scene_manager_previous_scene(app->scene_manager);
            consumed = true;
            break;
        }
        break;
    default:
        break;
    }
    
    return consumed;
}

static void theme_switcher_scene_settings_on_exit(void* context) {
    UNUSED(context);
}

const SceneManagerHandlers theme_switcher_scene_handlers = {
    .on_enter_handlers = {
        [ThemeSwitcherSceneMain] = theme_switcher_scene_main_on_enter,
        [ThemeSwitcherScenePreview] = theme_switcher_scene_preview_on_enter,
        [ThemeSwitcherSceneSettings] = theme_switcher_scene_settings_on_enter,
    },
    .on_event_handlers = {
        [ThemeSwitcherSceneMain] = theme_switcher_scene_main_on_event,
        [ThemeSwitcherScenePreview] = theme_switcher_scene_preview_on_event,
        [ThemeSwitcherSceneSettings] = theme_switcher_scene_settings_on_event,
    },
    .on_exit_handlers = {
        [ThemeSwitcherSceneMain] = theme_switcher_scene_main_on_exit,
        [ThemeSwitcherScenePreview] = theme_switcher_scene_preview_on_exit,
        [ThemeSwitcherSceneSettings] = theme_switcher_scene_settings_on_exit,
    },
    .scene_num = ThemeSwitcherSceneCount,
};