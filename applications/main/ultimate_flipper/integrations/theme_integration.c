#include "theme_integration.h"

#include <furi.h>
#include <gui/gui.h>

struct ThemeIntegration {
    ThemeType current_theme;
};

ThemeIntegration* theme_integration_alloc() {
    ThemeIntegration* integration = malloc(sizeof(ThemeIntegration));
    
    integration->current_theme = ThemeTypeInvaderZim; // Default to Zim theme
    
    return integration;
}

void theme_integration_free(ThemeIntegration* integration) {
    furi_assert(integration);
    free(integration);
}

bool theme_integration_set_theme(ThemeIntegration* integration, ThemeType theme) {
    furi_assert(integration);
    
    if(theme >= ThemeTypeCount) {
        return false;
    }
    
    integration->current_theme = theme;
    return true;
}

ThemeType theme_integration_get_current_theme(ThemeIntegration* integration) {
    furi_assert(integration);
    return integration->current_theme;
}

void theme_integration_apply_theme(ThemeIntegration* integration, Canvas* canvas) {
    furi_assert(integration);
    furi_assert(canvas);
    
    // Apply theme-specific colors
    switch(integration->current_theme) {
    case ThemeTypeInvaderZim:
        canvas_set_color(canvas, 0x00); // Black background
        canvas_clear(canvas);
        canvas_set_color(canvas, 0x0F); // Green text
        break;
    case ThemeTypeCourage:
        canvas_set_color(canvas, 0x00); // Black background
        canvas_clear(canvas);
        canvas_set_color(canvas, 0x1F); // Pink text
        break;
    case ThemeTypeJohnnyTest:
        canvas_set_color(canvas, 0x00); // Black background
        canvas_clear(canvas);
        canvas_set_color(canvas, 0x1F); // Yellow text
        break;
    case ThemeTypeEdEddEddy:
        canvas_set_color(canvas, 0x00); // Black background
        canvas_clear(canvas);
        canvas_set_color(canvas, 0x0F); // Green text
        break;
    case ThemeTypeKND:
        canvas_set_color(canvas, 0x00); // Black background
        canvas_clear(canvas);
        canvas_set_color(canvas, 0xE0); // Red text
        break;
    default:
        canvas_set_color(canvas, 0x00); // Black background
        canvas_clear(canvas);
        canvas_set_color(canvas, 0xFF); // White text
        break;
    }
}

void theme_integration_draw_character(ThemeIntegration* integration, Canvas* canvas, int x, int y) {
    furi_assert(integration);
    furi_assert(canvas);
    
    // Draw character based on current theme
    switch(integration->current_theme) {
    case ThemeTypeInvaderZim:
        // Draw Zim
        canvas_set_color(canvas, 0x0F); // Green
        canvas_draw_circle(canvas, x, y, 8);
        canvas_draw_line(canvas, x, y - 8, x, y - 12);
        canvas_draw_circle(canvas, x, y - 12, 2);
        canvas_set_color(canvas, 0xE0); // Red eyes
        canvas_draw_circle(canvas, x - 3, y - 2, 2);
        canvas_draw_circle(canvas, x + 3, y - 2, 2);
        break;
    case ThemeTypeCourage:
        // Draw Courage
        canvas_set_color(canvas, 0x1F); // Pink
        canvas_draw_circle(canvas, x, y, 8);
        canvas_draw_circle(canvas, x - 6, y - 6, 3);
        canvas_draw_circle(canvas, x + 6, y - 6, 3);
        canvas_set_color(canvas, 0xFF); // White eyes
        canvas_draw_circle(canvas, x - 3, y - 2, 3);
        canvas_draw_circle(canvas, x + 3, y - 2, 3);
        break;
    case ThemeTypeJohnnyTest:
        // Draw Johnny
        canvas_set_color(canvas, 0x1F); // Yellow
        canvas_draw_circle(canvas, x, y, 8);
        canvas_draw_line(canvas, x - 6, y - 8, x - 8, y - 12);
        canvas_draw_line(canvas, x + 6, y - 8, x + 8, y - 12);
        canvas_set_color(canvas, 0x0F); // Green goggles
        canvas_draw_circle(canvas, x - 3, y - 2, 3);
        canvas_draw_circle(canvas, x + 3, y - 2, 3);
        break;
    case ThemeTypeEdEddEddy:
        // Draw Ed
        canvas_set_color(canvas, 0x1F); // Yellow
        canvas_draw_circle(canvas, x, y, 10);
        canvas_draw_line(canvas, x - 8, y - 10, x - 10, y - 15);
        canvas_draw_line(canvas, x + 8, y - 10, x + 10, y - 15);
        canvas_set_color(canvas, 0x00); // Black eyes
        canvas_draw_dot(canvas, x - 2, y - 2);
        canvas_draw_dot(canvas, x + 2, y - 2);
        break;
    case ThemeTypeKND:
        // Draw KND operative
        canvas_set_color(canvas, 0x1F); // Yellow
        canvas_draw_circle(canvas, x, y, 8);
        canvas_set_color(canvas, 0x0F); // Green goggles
        canvas_draw_circle(canvas, x - 3, y - 2, 3);
        canvas_draw_circle(canvas, x + 3, y - 2, 3);
        canvas_set_color(canvas, 0xE0); // Red badge
        canvas_draw_circle(canvas, x, y + 5, 2);
        break;
    default:
        // Default character
        canvas_set_color(canvas, 0xFF); // White
        canvas_draw_circle(canvas, x, y, 8);
        canvas_draw_dot(canvas, x - 2, y - 2);
        canvas_draw_dot(canvas, x + 2, y - 2);
        break;
    }
}

void theme_integration_open_switcher(ThemeIntegration* integration) {
    furi_assert(integration);
    
    // Cycle through themes
    integration->current_theme = (integration->current_theme + 1) % ThemeTypeCount;
    
    FURI_LOG_I("ThemeIntegration", "Theme changed to: %d", integration->current_theme);
}