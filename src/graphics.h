#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <stdbool.h>
#include <stdint.h>

/* Logical resolution, the window is scaled to fit while keeping this aspect ratio */
#define WWIDTH 480
#define WHEIGHT 528

#define BLOCKSIZE 24
#define FIELDX 16			   /* Bottom left corner of the playfield */
#define FIELDY 16
#define PANELX (FIELDX + 10*BLOCKSIZE + 16) /* Left edge of the side panel */
#define PANELW (WWIDTH - PANELX - 16)

#define GHOSTALPHA 70

typedef struct color{
  uint8_t r, g, b, a;
} color_t;

extern const color_t g_piece_colors[];

int graphics_init(void);
void graphics_shutdown(void);
void graphics_begin_frame(void);
void graphics_end_frame(void);
void graphics_flush(void);
void graphics_toggle_fullscreen(void);
void graphics_screenshot(void);
float graphics_pixel_scale(void);

void graphics_quad(float x, float y, float w, float h, color_t top, color_t bottom);
void graphics_textured_quad(float x0, float y0, float x1, float y1,
			    float u0, float v0, float u1, float v1, color_t color);
void graphics_bind_texture(unsigned int tex);

void graphics_render_field(void);
void graphics_render_player(void);
void graphics_render_ghost_piece(void);
void graphics_render_side_panel(void);
void graphics_render_overlay(void);

#endif
