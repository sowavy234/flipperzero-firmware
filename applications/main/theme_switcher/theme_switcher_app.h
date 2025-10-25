#pragma once

#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <notification/notification.h>

#include "theme_manager.h"

typedef enum {
    ThemeSwitcherViewMain,
} ThemeSwitcherView;

typedef struct ThemeSwitcherApp ThemeSwitcherApp;

ThemeSwitcherApp* theme_switcher_app_alloc();
void theme_switcher_app_free(ThemeSwitcherApp* app);
int32_t theme_switcher_app(void* p);