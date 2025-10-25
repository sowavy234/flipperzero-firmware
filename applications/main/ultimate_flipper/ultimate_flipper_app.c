#include "ultimate_flipper_app.h"
#include "ultimate_flipper_scene.h"
#include "integrations/brute_force_integration.h"
#include "integrations/rolling_code_integration.h"
#include "integrations/theme_integration.h"

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>

#define TAG "UltimateFlipper"

struct UltimateFlipperApp {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
    NotificationApp* notifications;
    
    BruteForceIntegration* brute_force;
    RollingCodeIntegration* rolling_code;
    ThemeIntegration* theme;
    
    int selected_option;
    bool is_running;
};

static void ultimate_flipper_app_draw_callback(Canvas* canvas, void* context) {
    UltimateFlipperApp* app = context;
    canvas_clear(canvas);
    
    // Apply current theme
    theme_integration_apply_theme(app->theme, canvas);
    
    // Draw header with character
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 0, 10, "ULTIMATE FLIPPER");
    
    // Draw character based on theme
    theme_integration_draw_character(app->theme, canvas, 100, 20);
    
    // Draw menu options
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 0, 30, "1. Brute Force Attacks");
    canvas_draw_str(canvas, 0, 40, "2. Rolling Code Analysis");
    canvas_draw_str(canvas, 0, 50, "3. Theme Switcher");
    canvas_draw_str(canvas, 0, 60, "4. Settings");
    
    // Draw selection indicator
    canvas_draw_str(canvas, 0, 30 + (app->selected_option * 10), ">");
    
    // Draw status
    if(app->is_running) {
        canvas_draw_str(canvas, 0, 70, "Status: RUNNING");
    } else {
        canvas_draw_str(canvas, 0, 70, "Status: READY");
    }
}

static void ultimate_flipper_app_input_callback(InputEvent* input_event, void* context) {
    UltimateFlipperApp* app = context;
    
    if(input_event->type == InputTypePress) {
        switch(input_event->key) {
        case InputKeyUp:
            app->selected_option--;
            if(app->selected_option < 0) {
                app->selected_option = 3;
            }
            break;
        case InputKeyDown:
            app->selected_option++;
            if(app->selected_option > 3) {
                app->selected_option = 0;
            }
            break;
        case InputKeyOk:
            switch(app->selected_option) {
            case 0:
                brute_force_integration_start(app->brute_force);
                app->is_running = true;
                break;
            case 1:
                rolling_code_integration_start(app->rolling_code);
                app->is_running = true;
                break;
            case 2:
                theme_integration_open_switcher(app->theme);
                break;
            case 3:
                // Open settings
                break;
            }
            break;
        case InputKeyBack:
            if(app->is_running) {
                brute_force_integration_stop(app->brute_force);
                rolling_code_integration_stop(app->rolling_code);
                app->is_running = false;
            } else {
                view_dispatcher_stop(app->view_dispatcher);
            }
            break;
        default:
            break;
        }
    }
}

UltimateFlipperApp* ultimate_flipper_app_alloc() {
    UltimateFlipperApp* app = malloc(sizeof(UltimateFlipperApp));
    
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&ultimate_flipper_scene_handlers, app);
    
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(app->view_dispatcher, ultimate_flipper_scene_custom_event_callback);
    view_dispatcher_set_navigation_event_callback(app->view_dispatcher, ultimate_flipper_scene_back_event_callback);
    
    app->brute_force = brute_force_integration_alloc();
    app->rolling_code = rolling_code_integration_alloc();
    app->theme = theme_integration_alloc();
    
    app->selected_option = 0;
    app->is_running = false;
    
    // Set up view
    view_dispatcher_add_view(app->view_dispatcher, UltimateFlipperViewMain, 
                           ultimate_flipper_view_alloc());
    
    return app;
}

void ultimate_flipper_app_free(UltimateFlipperApp* app) {
    furi_assert(app);
    
    brute_force_integration_free(app->brute_force);
    rolling_code_integration_free(app->rolling_code);
    theme_integration_free(app->theme);
    
    view_dispatcher_remove_view(app->view_dispatcher, UltimateFlipperViewMain);
    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);
    
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    
    free(app);
}

int32_t ultimate_flipper_app(void* p) {
    UNUSED(p);
    
    UltimateFlipperApp* app = ultimate_flipper_app_alloc();
    
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    scene_manager_next_scene(app->scene_manager, UltimateFlipperSceneMain);
    view_dispatcher_run(app->view_dispatcher);
    
    ultimate_flipper_app_free(app);
    return 0;
}