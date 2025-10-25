#include "ultimate_flipper_view.h"

#include <gui/view.h>
#include <furi.h>

struct UltimateFlipperView {
    View* view;
};

static void ultimate_flipper_view_draw_callback(Canvas* canvas, void* model) {
    UNUSED(model);
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 0, 10, "Ultimate Flipper");
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 0, 25, "All-in-one firmware");
    canvas_draw_str(canvas, 0, 35, "with cartoon themes");
    canvas_draw_str(canvas, 0, 45, "and security tools");
}

static bool ultimate_flipper_view_input_callback(InputEvent* event, void* context) {
    UNUSED(event);
    UNUSED(context);
    return false;
}

UltimateFlipperView* ultimate_flipper_view_alloc() {
    UltimateFlipperView* view = malloc(sizeof(UltimateFlipperView));
    
    view->view = view_alloc();
    view_set_context(view->view, view);
    view_set_draw_callback(view->view, ultimate_flipper_view_draw_callback);
    view_set_input_callback(view->view, ultimate_flipper_view_input_callback);
    
    return view;
}

void ultimate_flipper_view_free(UltimateFlipperView* view) {
    furi_assert(view);
    
    view_free(view->view);
    free(view);
}

View* ultimate_flipper_view_get_view(UltimateFlipperView* view) {
    furi_assert(view);
    return view->view;
}