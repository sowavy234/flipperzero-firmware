#include "courage_theme.h"

#include <gui/gui.h>
#include <furi.h>

void courage_draw_character(Canvas* canvas, int x, int y) {
    // Draw Courage's pink fur and big eyes
    canvas_set_color(canvas, 0x1F); // Pink
    
    // Head (oval)
    canvas_draw_circle(canvas, x, y, 8);
    
    // Ears
    canvas_draw_circle(canvas, x - 6, y - 6, 3);
    canvas_draw_circle(canvas, x + 6, y - 6, 3);
    
    // Eyes (big and scared)
    canvas_set_color(canvas, 0xFF); // White
    canvas_draw_circle(canvas, x - 3, y - 2, 3);
    canvas_draw_circle(canvas, x + 3, y - 2, 3);
    
    // Pupils (black)
    canvas_set_color(canvas, 0x00);
    canvas_draw_circle(canvas, x - 3, y - 2, 1);
    canvas_draw_circle(canvas, x + 3, y - 2, 1);
    
    // Nose
    canvas_draw_circle(canvas, x, y + 1, 1);
    
    // Mouth (worried)
    canvas_draw_line(canvas, x - 2, y + 3, x + 2, y + 3);
}

void courage_draw_background(Canvas* canvas) {
    // Draw spooky background
    canvas_set_color(canvas, 0x00); // Black background
    canvas_clear(canvas);
    
    // Draw spooky trees
    canvas_set_color(canvas, 0x0F); // Dark green
    for(int i = 0; i < 5; i++) {
        int tree_x = i * 25;
        canvas_draw_line(canvas, tree_x, 50, tree_x, 30);
        canvas_draw_line(canvas, tree_x - 5, 30, tree_x + 5, 30);
    }
    
    // Draw spooky text
    canvas_set_color(canvas, 0x1F); // Pink
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 15, "COURAGE'S HOUSE");
}

void courage_draw_icon(Canvas* canvas, int x, int y) {
    // Draw a simplified Courage icon
    canvas_set_color(canvas, 0x1F); // Pink
    
    // Simple dog head
    canvas_draw_circle(canvas, x, y, 4);
    
    // Ears
    canvas_draw_circle(canvas, x - 3, y - 3, 2);
    canvas_draw_circle(canvas, x + 3, y - 3, 2);
    
    // Eyes
    canvas_set_color(canvas, 0x00); // Black
    canvas_draw_dot(canvas, x - 1, y - 1);
    canvas_draw_dot(canvas, x + 1, y - 1);
}