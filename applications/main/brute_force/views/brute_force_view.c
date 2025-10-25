#include "brute_force_view.h"

#include <gui/view.h>
#include <furi.h>

struct BruteForceView {
    View* view;
};

static void brute_force_view_draw_callback(Canvas* canvas, void* model) {
    UNUSED(model);
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 0, 10, "Brute Force Attack");
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 0, 25, "Educational Tool");
    canvas_draw_str(canvas, 0, 35, "For Security Research");
    
    canvas_draw_str(canvas, 0, 50, "Press OK to start");
    canvas_draw_str(canvas, 0, 60, "Press Back to exit");
}

static bool brute_force_view_input_callback(InputEvent* event, void* context) {
    UNUSED(event);
    UNUSED(context);
    return false;
}

BruteForceView* brute_force_view_alloc() {
    BruteForceView* view = malloc(sizeof(BruteForceView));
    
    view->view = view_alloc();
    view_set_context(view->view, view);
    view_set_draw_callback(view->view, brute_force_view_draw_callback);
    view_set_input_callback(view->view, brute_force_view_input_callback);
    
    return view;
}

void brute_force_view_free(BruteForceView* view) {
    furi_assert(view);
    
    view_free(view->view);
    free(view);
}

View* brute_force_view_get_view(BruteForceView* view) {
    furi_assert(view);
    return view->view;
}