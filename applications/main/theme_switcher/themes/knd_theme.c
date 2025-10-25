#include "knd_theme.h"

#include <gui/gui.h>
#include <furi.h>

void knd_draw_character(Canvas* canvas, int x, int y) {
    // Draw KND operative with goggles and uniform
    canvas_set_color(canvas, 0x1F); // Yellow skin
    
    // Head
    canvas_draw_circle(canvas, x, y, 8);
    
    // Goggles
    canvas_set_color(canvas, 0x0F); // Green
    canvas_draw_circle(canvas, x - 3, y - 2, 3);
    canvas_draw_circle(canvas, x + 3, y - 2, 3);
    canvas_draw_line(canvas, x - 3, y - 2, x + 3, y - 2);
    
    // Eyes
    canvas_set_color(canvas, 0x00); // Black
    canvas_draw_dot(canvas, x - 3, y - 2);
    canvas_draw_dot(canvas, x + 3, y - 2);
    
    // Mouth (determined)
    canvas_draw_line(canvas, x - 2, y + 2, x + 2, y + 2);
    
    // Uniform
    canvas_set_color(canvas, 0x0F); // Green
    canvas_draw_line(canvas, x, y + 8, x, y + 15);
    canvas_draw_line(canvas, x - 4, y + 15, x + 4, y + 15);
    
    // KND badge
    canvas_set_color(canvas, 0xE0); // Red
    canvas_draw_circle(canvas, x, y + 10, 2);
}

void knd_draw_background(Canvas* canvas) {
    // Draw KND treehouse background
    canvas_set_color(canvas, 0x00); // Black background
    canvas_clear(canvas);
    
    // Draw tree
    canvas_set_color(canvas, 0x0F); // Green
    canvas_draw_line(canvas, 60, 50, 60, 20);
    canvas_draw_line(canvas, 40, 20, 80, 20);
    canvas_draw_line(canvas, 40, 20, 50, 10);
    canvas_draw_line(canvas, 80, 20, 70, 10);
    
    // Draw treehouse
    canvas_set_color(canvas, 0x1F); // Yellow
    canvas_draw_line(canvas, 50, 30, 50, 25);
    canvas_draw_line(canvas, 50, 25, 70, 25);
    canvas_draw_line(canvas, 70, 25, 70, 30);
    
    // Draw KND text
    canvas_set_color(canvas, 0xE0); // Red
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 15, "KND TREEHOUSE");
}

void knd_draw_icon(Canvas* canvas, int x, int y) {
    // Draw a simplified KND icon
    canvas_set_color(canvas, 0x1F); // Yellow
    
    // Simple head with goggles
    canvas_draw_circle(canvas, x, y, 4);
    
    // Goggles
    canvas_set_color(canvas, 0x0F); // Green
    canvas_draw_circle(canvas, x - 1, y - 1, 2);
    canvas_draw_circle(canvas, x + 1, y - 1, 2);
    
    // KND badge
    canvas_set_color(canvas, 0xE0); // Red
    canvas_draw_circle(canvas, x, y + 2, 1);
}