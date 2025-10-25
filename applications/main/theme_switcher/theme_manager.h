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

typedef struct {
    ThemeType type;
    const char* name;
    const char* description;
    
    // Color scheme
    uint8_t background_color;
    uint8_t foreground_color;
    uint8_t accent_color;
    uint8_t text_color;
    
    // Character assets
    const char* character_icon;
    const char* character_animation;
    
    // Sound effects
    const char* button_sound;
    const char* success_sound;
    const char* error_sound;
} ThemeInfo;

typedef struct ThemeManager ThemeManager;

ThemeManager* theme_manager_alloc();
void theme_manager_free(ThemeManager* manager);

bool theme_manager_set_theme(ThemeManager* manager, ThemeType theme);
ThemeType theme_manager_get_current_theme(ThemeManager* manager);
const ThemeInfo* theme_manager_get_theme_info(ThemeManager* manager, ThemeType theme);

void theme_manager_apply_theme(ThemeManager* manager, Canvas* canvas);
void theme_manager_apply_character_animation(ThemeManager* manager, Canvas* canvas, int x, int y);

bool theme_manager_save_settings(ThemeManager* manager);
bool theme_manager_load_settings(ThemeManager* manager);