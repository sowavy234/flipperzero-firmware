#include "ultimate_flipper_scene.h"
#include "ultimate_flipper_app.h"

#include <furi.h>

bool ultimate_flipper_scene_custom_event_callback(void* context, uint32_t event) {
    UltimateFlipperApp* app = context;
    return scene_manager_handle_custom_event(app->scene_manager, event);
}

bool ultimate_flipper_scene_back_event_callback(void* context) {
    UltimateFlipperApp* app = context;
    return scene_manager_handle_back_event(app->scene_manager);
}

// Main scene
static void ultimate_flipper_scene_main_on_enter(void* context) {
    UltimateFlipperApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, UltimateFlipperViewMain);
}

static bool ultimate_flipper_scene_main_on_event(void* context, SceneManagerEvent event) {
    UltimateFlipperApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case UltimateFlipperCustomEventBruteForceStarted:
            scene_manager_next_scene(app->scene_manager, UltimateFlipperSceneBruteForce);
            consumed = true;
            break;
        case UltimateFlipperCustomEventRollingCodeStarted:
            scene_manager_next_scene(app->scene_manager, UltimateFlipperSceneRollingCode);
            consumed = true;
            break;
        case UltimateFlipperCustomEventThemeChanged:
            // Theme was changed, refresh display
            consumed = true;
            break;
        }
        break;
    default:
        break;
    }
    
    return consumed;
}

static void ultimate_flipper_scene_main_on_exit(void* context) {
    UNUSED(context);
}

// Brute Force scene
static void ultimate_flipper_scene_brute_force_on_enter(void* context) {
    UltimateFlipperApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, UltimateFlipperViewMain);
}

static bool ultimate_flipper_scene_brute_force_on_event(void* context, SceneManagerEvent event) {
    UltimateFlipperApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case UltimateFlipperCustomEventBruteForceStopped:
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

static void ultimate_flipper_scene_brute_force_on_exit(void* context) {
    UltimateFlipperApp* app = context;
    
    if(brute_force_integration_is_running(app->brute_force)) {
        brute_force_integration_stop(app->brute_force);
    }
}

// Rolling Code scene
static void ultimate_flipper_scene_rolling_code_on_enter(void* context) {
    UltimateFlipperApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, UltimateFlipperViewMain);
}

static bool ultimate_flipper_scene_rolling_code_on_event(void* context, SceneManagerEvent event) {
    UltimateFlipperApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case UltimateFlipperCustomEventRollingCodeStopped:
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

static void ultimate_flipper_scene_rolling_code_on_exit(void* context) {
    UltimateFlipperApp* app = context;
    
    if(rolling_code_integration_is_running(app->rolling_code)) {
        rolling_code_integration_stop(app->rolling_code);
    }
}

// Theme Switcher scene
static void ultimate_flipper_scene_theme_switcher_on_enter(void* context) {
    UltimateFlipperApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, UltimateFlipperViewMain);
}

static bool ultimate_flipper_scene_theme_switcher_on_event(void* context, SceneManagerEvent event) {
    UltimateFlipperApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case UltimateFlipperCustomEventThemeChanged:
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

static void ultimate_flipper_scene_theme_switcher_on_exit(void* context) {
    UNUSED(context);
}

// Settings scene
static void ultimate_flipper_scene_settings_on_enter(void* context) {
    UltimateFlipperApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, UltimateFlipperViewMain);
}

static bool ultimate_flipper_scene_settings_on_event(void* context, SceneManagerEvent event) {
    UltimateFlipperApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case UltimateFlipperCustomEventThemeChanged:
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

static void ultimate_flipper_scene_settings_on_exit(void* context) {
    UNUSED(context);
}

const SceneManagerHandlers ultimate_flipper_scene_handlers = {
    .on_enter_handlers = {
        [UltimateFlipperSceneMain] = ultimate_flipper_scene_main_on_enter,
        [UltimateFlipperSceneBruteForce] = ultimate_flipper_scene_brute_force_on_enter,
        [UltimateFlipperSceneRollingCode] = ultimate_flipper_scene_rolling_code_on_enter,
        [UltimateFlipperSceneThemeSwitcher] = ultimate_flipper_scene_theme_switcher_on_enter,
        [UltimateFlipperSceneSettings] = ultimate_flipper_scene_settings_on_enter,
    },
    .on_event_handlers = {
        [UltimateFlipperSceneMain] = ultimate_flipper_scene_main_on_event,
        [UltimateFlipperSceneBruteForce] = ultimate_flipper_scene_brute_force_on_event,
        [UltimateFlipperSceneRollingCode] = ultimate_flipper_scene_rolling_code_on_event,
        [UltimateFlipperSceneThemeSwitcher] = ultimate_flipper_scene_theme_switcher_on_event,
        [UltimateFlipperSceneSettings] = ultimate_flipper_scene_settings_on_event,
    },
    .on_exit_handlers = {
        [UltimateFlipperSceneMain] = ultimate_flipper_scene_main_on_exit,
        [UltimateFlipperSceneBruteForce] = ultimate_flipper_scene_brute_force_on_exit,
        [UltimateFlipperSceneRollingCode] = ultimate_flipper_scene_rolling_code_on_exit,
        [UltimateFlipperSceneThemeSwitcher] = ultimate_flipper_scene_theme_switcher_on_exit,
        [UltimateFlipperSceneSettings] = ultimate_flipper_scene_settings_on_exit,
    },
    .scene_num = UltimateFlipperSceneCount,
};