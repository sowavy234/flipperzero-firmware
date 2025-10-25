#pragma once

#include <furi.h>
#include <gui/gui.h>

typedef enum {
    ThemeTypeDefault,
    ThemeTypeInvaderZim,
    ThemeTypeCourage,
    ThemeTypeJohnnyTest,
    ThemeTypeEdEddEddy,
    ThemeTypeKND,
    ThemeTypeCount,
} ThemeType;

typedef struct ThemeIntegration ThemeIntegration;

ThemeIntegration* theme_integration_alloc();
void theme_integration_free(ThemeIntegration* integration);

bool theme_integration_set_theme(ThemeIntegration* integration, ThemeType theme);
ThemeType theme_integration_get_current_theme(ThemeIntegration* integration);

void theme_integration_apply_theme(ThemeIntegration* integration, Canvas* canvas);
void theme_integration_draw_character(ThemeIntegration* integration, Canvas* canvas, int x, int y);
void theme_integration_open_switcher(ThemeIntegration* integration);