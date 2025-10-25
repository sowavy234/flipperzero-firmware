#include "ed_edd_eddy_theme.h"

#include <gui/gui.h>
#include <furi.h>

void ed_edd_eddy_draw_character(Canvas* canvas, int x, int y) {
    // Draw Ed's big head and small body
    canvas_set_color(canvas, 0x1F); // Yellow skin
    
    // Head (big)
    canvas_draw_circle(canvas, x, y, 10);
    
    // Hair (spiky)
    canvas_draw_line(canvas, x - 8, y - 10, x - 10, y - 15);
    canvas_draw_line(canvas, x - 4, y - 10, x - 6, y - 15);
    canvas_draw_line(canvas, x, y - 10, x, y - 15);
    canvas_draw_line(canvas, x + 4, y - 10, x + 6, y - 15);
    canvas_draw_line(canvas, x + 8, y - 10, x + 10, y - 15);
    
    // Eyes (small and close together)
    canvas_set_color(canvas, 0x00); // Black
    canvas_draw_dot(canvas, x - 2, y - 2);
    canvas_draw_dot(canvas, x + 2, y - 2);
    
    // Mouth (big and goofy)
    canvas_draw_line(canvas, x - 6, y + 2, x + 6, y + 2);
    canvas_draw_line(canvas, x - 6, y + 2, x - 4, y + 4);
    canvas_draw_line(canvas, x + 6, y + 2, x + 4, y + 4);
    
    // Body (small)
    canvas_set_color(canvas, 0x0F); // Green shirt
    canvas_draw_line(canvas, x, y + 10, x, y + 15);
    canvas_draw_line(canvas, x - 3, y + 15, x + 3, y + 15);
}

void ed_edd_eddy_draw_background(Canvas* canvas) {
    // Draw cul-de-sac background
    canvas_set_color(canvas, 0x00); // Black background
    canvas_clear(canvas);
    
    // Draw houses
    canvas_set_color(canvas, 0x1F); // Yellow houses
    canvas_draw_line(canvas, 10, 50, 10, 30);
    canvas_draw_line(canvas, 10, 30, 20, 30);
    canvas_draw_line(canvas, 20, 30, 20, 50);
    
    canvas_draw_line(canvas, 30, 50, 30, 30);
    canvas_draw_line(canvas, 30, 30, 40, 30);
    canvas_draw_line(canvas, 40, 30, 40, 50);
    
    // Draw cul-de-sac text
    canvas_set_color(canvas, 0x0F); // Green
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 15, "CUL-DE-SAC");
}

void ed_edd_eddy_draw_icon(Canvas* canvas, int x, int y) {
    // Draw a simplified Ed icon
    canvas_set_color(canvas, 0x1F); // Yellow
    
    // Simple head with spiky hair
    canvas_draw_circle(canvas, x, y, 4);
    
    // Spiky hair
    canvas_draw_line(canvas, x - 3, y - 4, x - 4, y - 6);
    canvas_draw_line(canvas, x + 3, y - 4, x + 4, y - 6);
    
    // Eyes
    canvas_set_color(canvas, 0x00); // Black
    canvas_draw_dot(canvas, x - 1, y - 1);
    canvas_draw_dot(canvas, x + 1, y - 1);
}