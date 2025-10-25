#pragma once

#include <gui/view.h>

typedef struct UltimateFlipperView UltimateFlipperView;

UltimateFlipperView* ultimate_flipper_view_alloc();
void ultimate_flipper_view_free(UltimateFlipperView* view);

View* ultimate_flipper_view_get_view(UltimateFlipperView* view);