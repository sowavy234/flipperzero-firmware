#include "johnny_test_theme.h"

#include <gui/gui.h>
#include <furi.h>

void johnny_test_draw_character(Canvas* canvas, int x, int y) {
    // Draw Johnny's spiky hair and goggles
    canvas_set_color(canvas, 0x1F); // Yellow hair
    
    // Head
    canvas_draw_circle(canvas, x, y, 8);
    
    // Spiky hair
    canvas_draw_line(canvas, x - 6, y - 8, x - 8, y - 12);
    canvas_draw_line(canvas, x - 2, y - 8, x - 4, y - 12);
    canvas_draw_line(canvas, x + 2, y - 8, x + 4, y - 12);
    canvas_draw_line(canvas, x + 6, y - 8, x + 8, y - 12);
    
    // Goggles
    canvas_set_color(canvas, 0x0F); // Green
    canvas_draw_circle(canvas, x - 3, y - 2, 3);
    canvas_draw_circle(canvas, x + 3, y - 2, 3);
    canvas_draw_line(canvas, x - 3, y - 2, x + 3, y - 2);
    
    // Eyes
    canvas_set_color(canvas, 0x00); // Black
    canvas_draw_dot(canvas, x - 3, y - 2);
    canvas_draw_dot(canvas, x + 3, y - 2);
    
    // Mouth (excited)
    canvas_draw_line(canvas, x - 2, y + 2, x + 2, y + 2);
    canvas_draw_line(canvas, x - 2, y + 2, x - 1, y + 4);
    canvas_draw_line(canvas, x + 2, y + 2, x + 1, y + 4);
}

void johnny_test_draw_background(Canvas* canvas) {
    // Draw science lab background
    canvas_set_color(canvas, 0x00); // Black background
    canvas_clear(canvas);
    
    // Draw lab equipment
    canvas_set_color(canvas, 0x0F); // Green
    canvas_draw_line(canvas, 20, 40, 20, 20);
    canvas_draw_line(canvas, 20, 20, 30, 20);
    canvas_draw_line(canvas, 30, 20, 30, 40);
    
    // Draw test tubes
    canvas_draw_line(canvas, 50, 40, 50, 25);
    canvas_draw_line(canvas, 60, 40, 60, 25);
    canvas_draw_line(canvas, 70, 40, 70, 25);
    
    // Draw lab text
    canvas_set_color(canvas, 0x1F); // Yellow
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 15, "JOHNNY'S LAB");
}

void johnny_test_draw_icon(Canvas* canvas, int x, int y) {
    // Draw a simplified Johnny icon
    canvas_set_color(canvas, 0x1F); // Yellow
    
    // Simple head with spiky hair
    canvas_draw_circle(canvas, x, y, 4);
    
    // Spiky hair
    canvas_draw_line(canvas, x - 3, y - 4, x - 4, y - 6);
    canvas_draw_line(canvas, x + 3, y - 4, x + 4, y - 6);
    
    // Goggles
    canvas_set_color(canvas, 0x0F); // Green
    canvas_draw_circle(canvas, x - 1, y - 1, 2);
    canvas_draw_circle(canvas, x + 1, y - 1, 2);
}