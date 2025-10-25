#include "invader_zim_theme.h"

#include <gui/gui.h>
#include <furi.h>

void invader_zim_draw_character(Canvas* canvas, int x, int y) {
    // Draw Zim's characteristic green skin and antenna
    canvas_set_color(canvas, 0x0F); // Green
    
    // Head (circle)
    canvas_draw_circle(canvas, x, y, 8);
    
    // Antenna
    canvas_draw_line(canvas, x, y - 8, x, y - 12);
    canvas_draw_circle(canvas, x, y - 12, 2);
    
    // Eyes (red)
    canvas_set_color(canvas, 0xE0); // Red
    canvas_draw_circle(canvas, x - 3, y - 2, 2);
    canvas_draw_circle(canvas, x + 3, y - 2, 2);
    
    // Mouth (evil grin)
    canvas_set_color(canvas, 0x00); // Black
    canvas_draw_line(canvas, x - 4, y + 2, x + 4, y + 2);
    canvas_draw_line(canvas, x - 4, y + 2, x - 2, y + 4);
    canvas_draw_line(canvas, x + 4, y + 2, x + 2, y + 4);
}

void invader_zim_draw_background(Canvas* canvas) {
    // Draw space background with stars
    canvas_set_color(canvas, 0x00); // Black background
    canvas_clear(canvas);
    
    // Draw stars
    canvas_set_color(canvas, 0xFF); // White stars
    for(int i = 0; i < 20; i++) {
        int star_x = (i * 7) % 128;
        int star_y = (i * 11) % 64;
        canvas_draw_dot(canvas, star_x, star_y);
    }
    
    // Draw alien text
    canvas_set_color(canvas, 0x0F); // Green
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 15, "ZIM'S DOMAIN");
}

void invader_zim_draw_icon(Canvas* canvas, int x, int y) {
    // Draw a simplified Zim icon
    canvas_set_color(canvas, 0x0F); // Green
    
    // Simple alien head
    canvas_draw_circle(canvas, x, y, 4);
    
    // Antenna
    canvas_draw_line(canvas, x, y - 4, x, y - 6);
    canvas_draw_circle(canvas, x, y - 6, 1);
    
    // Eyes
    canvas_set_color(canvas, 0xE0); // Red
    canvas_draw_dot(canvas, x - 1, y - 1);
    canvas_draw_dot(canvas, x + 1, y - 1);
}