#include "theme_manager.h"
#include "themes/invader_zim_theme.h"
#include "themes/courage_theme.h"
#include "themes/johnny_test_theme.h"
#include "themes/ed_edd_eddy_theme.h"
#include "themes/knd_theme.h"

#include <furi.h>
#include <storage/storage.h>
#include <stream/stream.h>
#include <stream/buffered_file_stream.h>

#define THEME_SETTINGS_PATH "/ext/theme_settings.txt"

static const ThemeInfo theme_infos[ThemeTypeCount] = {
    [ThemeTypeDefault] = {
        .type = ThemeTypeDefault,
        .name = "Default",
        .description = "Original Flipper theme",
        .background_color = 0x00,
        .foreground_color = 0xFF,
        .accent_color = 0x0F,
        .text_color = 0xFF,
        .character_icon = NULL,
        .character_animation = NULL,
        .button_sound = NULL,
        .success_sound = NULL,
        .error_sound = NULL,
    },
    [ThemeTypeInvaderZim] = {
        .type = ThemeTypeInvaderZim,
        .name = "Invader Zim",
        .description = "Zim's evil theme",
        .background_color = 0x00,
        .foreground_color = 0x0F,
        .accent_color = 0xE0,
        .text_color = 0xFF,
        .character_icon = "zim_icon",
        .character_animation = "zim_animation",
        .button_sound = "zim_button",
        .success_sound = "zim_success",
        .error_sound = "zim_error",
    },
    [ThemeTypeCourage] = {
        .type = ThemeTypeCourage,
        .name = "Courage",
        .description = "Courage the Cowardly Dog",
        .background_color = 0x00,
        .foreground_color = 0x1F,
        .accent_color = 0xE0,
        .text_color = 0xFF,
        .character_icon = "courage_icon",
        .character_animation = "courage_animation",
        .button_sound = "courage_button",
        .success_sound = "courage_success",
        .error_sound = "courage_error",
    },
    [ThemeTypeJohnnyTest] = {
        .type = ThemeTypeJohnnyTest,
        .name = "Johnny Test",
        .description = "Johnny's test theme",
        .background_color = 0x00,
        .foreground_color = 0x0F,
        .accent_color = 0x1F,
        .text_color = 0xFF,
        .character_icon = "johnny_icon",
        .character_animation = "johnny_animation",
        .button_sound = "johnny_button",
        .success_sound = "johnny_success",
        .error_sound = "johnny_error",
    },
    [ThemeTypeEdEddEddy] = {
        .type = ThemeTypeEdEddEddy,
        .name = "Ed, Edd & Eddy",
        .description = "The cul-de-sac crew",
        .background_color = 0x00,
        .foreground_color = 0x1F,
        .accent_color = 0xE0,
        .text_color = 0xFF,
        .character_icon = "ed_icon",
        .character_animation = "ed_animation",
        .button_sound = "ed_button",
        .success_sound = "ed_success",
        .error_sound = "ed_error",
    },
    [ThemeTypeKND] = {
        .type = ThemeTypeKND,
        .name = "Kids Next Door",
        .description = "KND operative theme",
        .background_color = 0x00,
        .foreground_color = 0x0F,
        .accent_color = 0x1F,
        .text_color = 0xFF,
        .character_icon = "knd_icon",
        .character_animation = "knd_animation",
        .button_sound = "knd_button",
        .success_sound = "knd_success",
        .error_sound = "knd_error",
    },
};

struct ThemeManager {
    ThemeType current_theme;
    Storage* storage;
};

ThemeManager* theme_manager_alloc() {
    ThemeManager* manager = malloc(sizeof(ThemeManager));
    
    manager->current_theme = ThemeTypeDefault;
    manager->storage = furi_record_open(RECORD_STORAGE);
    
    // Load saved theme
    theme_manager_load_settings(manager);
    
    return manager;
}

void theme_manager_free(ThemeManager* manager) {
    furi_assert(manager);
    
    furi_record_close(RECORD_STORAGE);
    free(manager);
}

bool theme_manager_set_theme(ThemeManager* manager, ThemeType theme) {
    furi_assert(manager);
    
    if(theme >= ThemeTypeCount) {
        return false;
    }
    
    manager->current_theme = theme;
    theme_manager_save_settings(manager);
    
    FURI_LOG_I("ThemeManager", "Theme changed to: %s", theme_infos[theme].name);
    return true;
}

ThemeType theme_manager_get_current_theme(ThemeManager* manager) {
    furi_assert(manager);
    return manager->current_theme;
}

const ThemeInfo* theme_manager_get_theme_info(ThemeManager* manager, ThemeType theme) {
    furi_assert(manager);
    
    if(theme >= ThemeTypeCount) {
        return NULL;
    }
    
    return &theme_infos[theme];
}

void theme_manager_apply_theme(ThemeManager* manager, Canvas* canvas) {
    furi_assert(manager);
    furi_assert(canvas);
    
    const ThemeInfo* theme = &theme_infos[manager->current_theme];
    
    // Apply color scheme
    canvas_set_color(canvas, theme->background_color);
    canvas_clear(canvas);
    
    canvas_set_color(canvas, theme->text_color);
    canvas_set_font(canvas, FontPrimary);
}

void theme_manager_apply_character_animation(ThemeManager* manager, Canvas* canvas, int x, int y) {
    furi_assert(manager);
    furi_assert(canvas);
    
    const ThemeInfo* theme = &theme_infos[manager->current_theme];
    
    if(!theme->character_animation) {
        return;
    }
    
    // Apply character-specific animation
    switch(manager->current_theme) {
    case ThemeTypeInvaderZim:
        invader_zim_draw_character(canvas, x, y);
        break;
    case ThemeTypeCourage:
        courage_draw_character(canvas, x, y);
        break;
    case ThemeTypeJohnnyTest:
        johnny_test_draw_character(canvas, x, y);
        break;
    case ThemeTypeEdEddEddy:
        ed_edd_eddy_draw_character(canvas, x, y);
        break;
    case ThemeTypeKND:
        knd_draw_character(canvas, x, y);
        break;
    default:
        break;
    }
}

bool theme_manager_save_settings(ThemeManager* manager) {
    furi_assert(manager);
    
    Stream* stream = file_stream_alloc(manager->storage);
    bool success = false;
    
    if(file_stream_open(stream, THEME_SETTINGS_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        stream_write_format(stream, "theme=%d\n", manager->current_theme);
        success = true;
    }
    
    file_stream_close(stream);
    stream_free(stream);
    
    return success;
}

bool theme_manager_load_settings(ThemeManager* manager) {
    furi_assert(manager);
    
    Stream* stream = file_stream_alloc(manager->storage);
    bool success = false;
    
    if(file_stream_open(stream, THEME_SETTINGS_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        char line[64];
        if(stream_read_line(stream, line, sizeof(line))) {
            int theme_value;
            if(sscanf(line, "theme=%d", &theme_value) == 1) {
                if(theme_value >= 0 && theme_value < ThemeTypeCount) {
                    manager->current_theme = (ThemeType)theme_value;
                    success = true;
                }
            }
        }
    }
    
    file_stream_close(stream);
    stream_free(stream);
    
    return success;
}