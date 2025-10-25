#include "rolling_code_app.h"
#include "rolling_code_scene.h"
#include "rolling_code_analyzer.h"

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>

#define TAG "RollingCode"

struct RollingCodeApp {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
    NotificationApp* notifications;
    
    RollingCodeAnalyzer* analyzer;
    
    FuriString* current_protocol;
    uint32_t captured_codes;
    bool is_analyzing;
};

static void rolling_code_app_draw_callback(Canvas* canvas, void* context) {
    RollingCodeApp* app = context;
    canvas_clear(canvas);
    
    // Draw header
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 0, 10, "ROLLING CODE ANALYZER");
    
    // Draw current status
    canvas_set_font(canvas, FontSecondary);
    if(app->is_analyzing) {
        canvas_draw_str(canvas, 0, 25, "Status: ANALYZING");
        canvas_draw_str_fmt(canvas, 0, 35, "Codes: %lu", app->captured_codes);
        canvas_draw_str_fmt(canvas, 0, 45, "Protocol: %s", 
                           furi_string_get_cstr(app->current_protocol));
    } else {
        canvas_draw_str(canvas, 0, 25, "Status: STOPPED");
        canvas_draw_str(canvas, 0, 35, "Press OK to start");
    }
    
    // Draw controls
    canvas_draw_str(canvas, 0, 64, "OK=Start/Stop  Back=Exit");
}

static void rolling_code_app_input_callback(InputEvent* input_event, void* context) {
    RollingCodeApp* app = context;
    
    if(input_event->type == InputTypePress) {
        switch(input_event->key) {
        case InputKeyOk:
            if(app->is_analyzing) {
                rolling_code_analyzer_stop(app->analyzer);
                app->is_analyzing = false;
            } else {
                rolling_code_analyzer_start(app->analyzer);
                app->is_analyzing = true;
            }
            break;
        case InputKeyBack:
            if(app->is_analyzing) {
                rolling_code_analyzer_stop(app->analyzer);
            }
            view_dispatcher_stop(app->view_dispatcher);
            break;
        default:
            break;
        }
    }
}

RollingCodeApp* rolling_code_app_alloc() {
    RollingCodeApp* app = malloc(sizeof(RollingCodeApp));
    
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&rolling_code_scene_handlers, app);
    
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(app->view_dispatcher, rolling_code_scene_custom_event_callback);
    view_dispatcher_set_navigation_event_callback(app->view_dispatcher, rolling_code_scene_back_event_callback);
    
    app->analyzer = rolling_code_analyzer_alloc();
    
    app->current_protocol = furi_string_alloc();
    app->captured_codes = 0;
    app->is_analyzing = false;
    
    // Set up view
    view_dispatcher_add_view(app->view_dispatcher, RollingCodeViewMain, 
                           rolling_code_view_alloc());
    
    return app;
}

void rolling_code_app_free(RollingCodeApp* app) {
    furi_assert(app);
    
    rolling_code_analyzer_free(app->analyzer);
    
    furi_string_free(app->current_protocol);
    
    view_dispatcher_remove_view(app->view_dispatcher, RollingCodeViewMain);
    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);
    
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    
    free(app);
}

int32_t rolling_code_app(void* p) {
    UNUSED(p);
    
    RollingCodeApp* app = rolling_code_app_alloc();
    
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    scene_manager_next_scene(app->scene_manager, RollingCodeSceneMain);
    view_dispatcher_run(app->view_dispatcher);
    
    rolling_code_app_free(app);
    return 0;
}