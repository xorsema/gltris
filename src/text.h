#ifndef TEXT_H
#define TEXT_H

#include "graphics.h"

#define FONTPATH "res/Segment14.otf"

/* Font sizes (line height in logical pixels) */
#define TEXT_SMALL 14
#define TEXT_MEDIUM 22
#define TEXT_LARGE 44

int text_init(void);
void text_shutdown(void);
float text_width(const char *t, unsigned int size);
void text_print(float x, float y, unsigned int size, const char *t, color_t color);
void text_print_centered(float cx, float y, unsigned int size, const char *t, color_t color);

#endif
