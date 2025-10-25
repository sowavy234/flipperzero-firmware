#include "theme_switcher_app.h"
#include "theme_switcher_scene.h"
#include "theme_manager.h"

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>

#define TAG "ThemeSwitcher"

struct ThemeSwitcherApp {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
    NotificationApp* notifications;
    
    ThemeManager* theme_manager;
    
    int selected_theme;
    bool theme_changed;
};

static void theme_switcher_app_draw_callback(Canvas* canvas, void* context) {
    ThemeSwitcherApp* app = context;
    canvas_clear(canvas);
    
    // Apply current theme
    theme_manager_apply_theme(app->theme_manager, canvas);
    
    // Draw header
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 0, 10, "THEME SWITCHER");
    
    // Draw current theme
    const ThemeInfo* current_theme = theme_manager_get_theme_info(app->theme_manager, 
                                                                  theme_manager_get_current_theme(app->theme_manager));
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str_fmt(canvas, 0, 25, "Current: %s", current_theme->name);
    canvas_draw_str_fmt(canvas, 0, 35, "Desc: %s", current_theme->description);
    
    // Draw character
    theme_manager_apply_character_animation(app->theme_manager, canvas, 100, 30);
    
    // Draw controls
    canvas_draw_str(canvas, 0, 50, "Up/Down: Select");
    canvas_draw_str(canvas, 0, 60, "OK: Apply  Back: Exit");
}

static void theme_switcher_app_input_callback(InputEvent* input_event, void* context) {
    ThemeSwitcherApp* app = context;
    
    if(input_event->type == InputTypePress) {
        switch(input_event->key) {
        case InputKeyUp:
            app->selected_theme--;
            if(app->selected_theme < 0) {
                app->selected_theme = ThemeTypeCount - 1;
            }
            break;
        case InputKeyDown:
            app->selected_theme++;
            if(app->selected_theme >= ThemeTypeCount) {
                app->selected_theme = 0;
            }
            break;
        case InputKeyOk:
            theme_manager_set_theme(app->theme_manager, (ThemeType)app->selected_theme);
            app->theme_changed = true;
            notification_message(app->notifications, &sequence_success);
            break;
        case InputKeyBack:
            view_dispatcher_stop(app->view_dispatcher);
            break;
        default:
            break;
        }
    }
}

ThemeSwitcherApp* theme_switcher_app_alloc() {
    ThemeSwitcherApp* app = malloc(sizeof(ThemeSwitcherApp));
    
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&theme_switcher_scene_handlers, app);
    
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(app->view_dispatcher, theme_switcher_scene_custom_event_callback);
    view_dispatcher_set_navigation_event_callback(app->view_dispatcher, theme_switcher_scene_back_event_callback);
    
    app->theme_manager = theme_manager_alloc();
    app->selected_theme = theme_manager_get_current_theme(app->theme_manager);
    app->theme_changed = false;
    
    // Set up view
    view_dispatcher_add_view(app->view_dispatcher, ThemeSwitcherViewMain, 
                           theme_switcher_view_alloc());
    
    return app;
}

void theme_switcher_app_free(ThemeSwitcherApp* app) {
    furi_assert(app);
    
    theme_manager_free(app->theme_manager);
    
    view_dispatcher_remove_view(app->view_dispatcher, ThemeSwitcherViewMain);
    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);
    
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    
    free(app);
}

int32_t theme_switcher_app(void* p) {
    UNUSED(p);
    
    ThemeSwitcherApp* app = theme_switcher_app_alloc();
    
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    scene_manager_next_scene(app->scene_manager, ThemeSwitcherSceneMain);
    view_dispatcher_run(app->view_dispatcher);
    
    theme_switcher_app_free(app);
    return 0;
}