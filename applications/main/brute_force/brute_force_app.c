#include "brute_force_app.h"
#include "brute_force_scene.h"
#include "brute_force_worker.h"

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>

#define TAG "BruteForce"

struct BruteForceApp {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
    NotificationApp* notifications;
    
    BruteForceWorker* worker;
    BruteForceAttack* attack;
    
    FuriString* current_protocol;
    FuriString* current_attack_type;
    uint32_t current_attempts;
    uint32_t max_attempts;
    bool is_running;
};

static void brute_force_app_draw_callback(Canvas* canvas, void* context) {
    BruteForceApp* app = context;
    canvas_clear(canvas);
    
    // Draw header
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 0, 10, "BRUTE FORCE ATTACK");
    
    // Draw current status
    canvas_set_font(canvas, FontSecondary);
    if(app->is_running) {
        canvas_draw_str(canvas, 0, 25, "Status: RUNNING");
        canvas_draw_str_fmt(canvas, 0, 35, "Attempts: %lu/%lu", 
                           app->current_attempts, app->max_attempts);
        canvas_draw_str_fmt(canvas, 0, 45, "Protocol: %s", 
                           furi_string_get_cstr(app->current_protocol));
        canvas_draw_str_fmt(canvas, 0, 55, "Type: %s", 
                           furi_string_get_cstr(app->current_attack_type));
    } else {
        canvas_draw_str(canvas, 0, 25, "Status: STOPPED");
        canvas_draw_str(canvas, 0, 35, "Press OK to start");
    }
    
    // Draw controls
    canvas_draw_str(canvas, 0, 64, "OK=Start/Stop  Back=Exit");
}

static void brute_force_app_input_callback(InputEvent* input_event, void* context) {
    BruteForceApp* app = context;
    
    if(input_event->type == InputTypePress) {
        switch(input_event->key) {
        case InputKeyOk:
            if(app->is_running) {
                brute_force_worker_stop(app->worker);
                app->is_running = false;
            } else {
                brute_force_worker_start(app->worker, app->attack);
                app->is_running = true;
            }
            break;
        case InputKeyBack:
            if(app->is_running) {
                brute_force_worker_stop(app->worker);
            }
            view_dispatcher_stop(app->view_dispatcher);
            break;
        default:
            break;
        }
    }
}

BruteForceApp* brute_force_app_alloc() {
    BruteForceApp* app = malloc(sizeof(BruteForceApp));
    
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&brute_force_scene_handlers, app);
    
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(app->view_dispatcher, brute_force_scene_custom_event_callback);
    view_dispatcher_set_navigation_event_callback(app->view_dispatcher, brute_force_scene_back_event_callback);
    
    app->worker = brute_force_worker_alloc();
    app->attack = brute_force_attack_alloc();
    
    app->current_protocol = furi_string_alloc();
    app->current_attack_type = furi_string_alloc();
    app->current_attempts = 0;
    app->max_attempts = 1000;
    app->is_running = false;
    
    // Set up view
    view_dispatcher_add_view(app->view_dispatcher, BruteForceViewMain, 
                           brute_force_view_alloc());
    
    return app;
}

void brute_force_app_free(BruteForceApp* app) {
    furi_assert(app);
    
    brute_force_worker_free(app->worker);
    brute_force_attack_free(app->attack);
    
    furi_string_free(app->current_protocol);
    furi_string_free(app->current_attack_type);
    
    view_dispatcher_remove_view(app->view_dispatcher, BruteForceViewMain);
    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);
    
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    
    free(app);
}

int32_t brute_force_app(void* p) {
    UNUSED(p);
    
    BruteForceApp* app = brute_force_app_alloc();
    
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    scene_manager_next_scene(app->scene_manager, BruteForceSceneMain);
    view_dispatcher_run(app->view_dispatcher);
    
    brute_force_app_free(app);
    return 0;
}