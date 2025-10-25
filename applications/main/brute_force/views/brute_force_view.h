#pragma once

#include <gui/view.h>

typedef struct BruteForceView BruteForceView;

BruteForceView* brute_force_view_alloc();
void brute_force_view_free(BruteForceView* view);

View* brute_force_view_get_view(BruteForceView* view);