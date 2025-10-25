#include "brute_force_scene.h"
#include "brute_force_app.h"
#include "brute_force_worker.h"

#include <furi.h>

bool brute_force_scene_custom_event_callback(void* context, uint32_t event) {
    BruteForceApp* app = context;
    return scene_manager_handle_custom_event(app->scene_manager, event);
}

bool brute_force_scene_back_event_callback(void* context) {
    BruteForceApp* app = context;
    return scene_manager_handle_back_event(app->scene_manager);
}

// Main scene
static void brute_force_scene_main_on_enter(void* context) {
    BruteForceApp* app = context;
    
    view_dispatcher_switch_to_view(app->view_dispatcher, BruteForceViewMain);
}

static bool brute_force_scene_main_on_event(void* context, SceneManagerEvent event) {
    BruteForceApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case BruteForceCustomEventAttackStarted:
            scene_manager_next_scene(app->scene_manager, BruteForceSceneAttack);
            consumed = true;
            break;
        case BruteForceCustomEventAttackStopped:
            scene_manager_previous_scene(app->scene_manager);
            consumed = true;
            break;
        case BruteForceCustomEventAttackComplete:
            scene_manager_next_scene(app->scene_manager, BruteForceSceneResults);
            consumed = true;
            break;
        }
        break;
    default:
        break;
    }
    
    return consumed;
}

static void brute_force_scene_main_on_exit(void* context) {
    UNUSED(context);
}

// Attack scene
static void brute_force_scene_attack_on_enter(void* context) {
    BruteForceApp* app = context;
    
    // Start the attack
    brute_force_worker_start(app->worker, app->attack);
    app->is_running = true;
}

static bool brute_force_scene_attack_on_event(void* context, SceneManagerEvent event) {
    BruteForceApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case BruteForceCustomEventAttackStopped:
            app->is_running = false;
            scene_manager_previous_scene(app->scene_manager);
            consumed = true;
            break;
        case BruteForceCustomEventAttackComplete:
            app->is_running = false;
            scene_manager_next_scene(app->scene_manager, BruteForceSceneResults);
            consumed = true;
            break;
        case BruteForceCustomEventAttackError:
            app->is_running = false;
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

static void brute_force_scene_attack_on_exit(void* context) {
    BruteForceApp* app = context;
    
    if(app->is_running) {
        brute_force_worker_stop(app->worker);
        app->is_running = false;
    }
}

// Results scene
static void brute_force_scene_results_on_enter(void* context) {
    BruteForceApp* app = context;
    
    // Display results
    view_dispatcher_switch_to_view(app->view_dispatcher, BruteForceViewMain);
}

static bool brute_force_scene_results_on_event(void* context, SceneManagerEvent event) {
    BruteForceApp* app = context;
    bool consumed = false;
    
    switch(event.type) {
    case SceneManagerEventTypeCustom:
        switch(event.event) {
        case BruteForceCustomEventAttackStarted:
            scene_manager_next_scene(app->scene_manager, BruteForceSceneAttack);
            consumed = true;
            break;
        }
        break;
    default:
        break;
    }
    
    return consumed;
}

static void brute_force_scene_results_on_exit(void* context) {
    UNUSED(context);
}

const SceneManagerHandlers brute_force_scene_handlers = {
    .on_enter_handlers = {
        [BruteForceSceneMain] = brute_force_scene_main_on_enter,
        [BruteForceSceneAttack] = brute_force_scene_attack_on_enter,
        [BruteForceSceneResults] = brute_force_scene_results_on_enter,
    },
    .on_event_handlers = {
        [BruteForceSceneMain] = brute_force_scene_main_on_event,
        [BruteForceSceneAttack] = brute_force_scene_attack_on_event,
        [BruteForceSceneResults] = brute_force_scene_results_on_event,
    },
    .on_exit_handlers = {
        [BruteForceSceneMain] = brute_force_scene_main_on_exit,
        [BruteForceSceneAttack] = brute_force_scene_attack_on_exit,
        [BruteForceSceneResults] = brute_force_scene_results_on_exit,
    },
    .scene_num = BruteForceSceneCount,
};