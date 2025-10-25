#include "theme_switcher_view.h"

#include <gui/view.h>
#include <furi.h>

struct ThemeSwitcherView {
    View* view;
};

static void theme_switcher_view_draw_callback(Canvas* canvas, void* model) {
    UNUSED(model);
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 0, 10, "Theme Switcher");
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 0, 25, "Select a theme");
    canvas_draw_str(canvas, 0, 35, "Press OK to apply");
    canvas_draw_str(canvas, 0, 45, "Press Back to exit");
}

static bool theme_switcher_view_input_callback(InputEvent* event, void* context) {
    UNUSED(event);
    UNUSED(context);
    return false;
}

ThemeSwitcherView* theme_switcher_view_alloc() {
    ThemeSwitcherView* view = malloc(sizeof(ThemeSwitcherView));
    
    view->view = view_alloc();
    view_set_context(view->view, view);
    view_set_draw_callback(view->view, theme_switcher_view_draw_callback);
    view_set_input_callback(view->view, theme_switcher_view_input_callback);
    
    return view;
}

void theme_switcher_view_free(ThemeSwitcherView* view) {
    furi_assert(view);
    
    view_free(view->view);
    free(view);
}

View* theme_switcher_view_get_view(ThemeSwitcherView* view) {
    furi_assert(view);
    return view->view;
}