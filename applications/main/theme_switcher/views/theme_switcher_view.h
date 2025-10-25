#pragma once

#include <gui/view.h>

typedef struct ThemeSwitcherView ThemeSwitcherView;

ThemeSwitcherView* theme_switcher_view_alloc();
void theme_switcher_view_free(ThemeSwitcherView* view);

View* theme_switcher_view_get_view(ThemeSwitcherView* view);