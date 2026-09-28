#include <stdlib.h>
#include <SDL3/SDL.h>

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "stb_truetype.h"

#include "gl.h"
#include "graphics.h"
#include "text.h"

#define FIRSTCHAR 32
#define NUMCHARS 95   /* Printable ASCII */
#define NUMSIZES 3

static const unsigned int sizes[NUMSIZES] = { TEXT_SMALL, TEXT_MEDIUM, TEXT_LARGE };

static void		*font_data;
static stbtt_packedchar chars[NUMSIZES][NUMCHARS];
static GLuint		atlas;
static int		atlas_w, atlas_h;
static float		baked_scale;  /* Pixel scale the atlas was made for */

/* Rasterize every size of the font into one texture, at the current pixel scale so it stays sharp */
static int bake_atlas(float scale){
  stbtt_pack_context	pc;
  stbtt_pack_range	ranges[NUMSIZES];
  unsigned char		*bitmap;
  int			i;

  for(i = 0; i < NUMSIZES; i++){
    ranges[i].font_size = sizes[i] * scale;
    ranges[i].first_unicode_codepoint_in_range = FIRSTCHAR;
    ranges[i].array_of_unicode_codepoints = NULL;
    ranges[i].num_chars = NUMCHARS;
    ranges[i].chardata_for_range = chars[i];
  }

  /* Grow the atlas until everything fits */
  for(atlas_w = atlas_h = 256; atlas_w <= 8192; atlas_w *= 2, atlas_h *= 2){
    bool ok;

    if((bitmap = malloc(atlas_w * atlas_h)) == NULL)
      return 1;
    if(!stbtt_PackBegin(&pc, bitmap, atlas_w, atlas_h, 0, 1, NULL)){
      free(bitmap);
      return 1;
    }
    ok = stbtt_PackFontRanges(&pc, font_data, 0, ranges, NUMSIZES);
    stbtt_PackEnd(&pc);

    if(ok)
      break;
    free(bitmap);
    bitmap = NULL;
  }
  if(bitmap == NULL)
    return 1;

  graphics_flush(); /* Anything queued may still use the old atlas */
  if(atlas == 0)
    glGenTextures(1, &atlas);
  glBindTexture(GL_TEXTURE_2D, atlas);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, atlas_w, atlas_h, 0, GL_RED, GL_UNSIGNED_BYTE, bitmap);
  free(bitmap);

  baked_scale = scale;
  return 0;
}

/* Load the font, looking next to the executable first */
int text_init(void){
  char path[1024];

  SDL_snprintf(path, sizeof(path), "%s%s", SDL_GetBasePath(), FONTPATH);
  if((font_data = SDL_LoadFile(path, NULL)) == NULL)
    font_data = SDL_LoadFile(FONTPATH, NULL);
  if(font_data == NULL){
    SDL_Log("Couldn't load font %s: %s", FONTPATH, SDL_GetError());
    return 1;
  }

  return bake_atlas(graphics_pixel_scale());
}

void text_shutdown(void){
  glDeleteTextures(1, &atlas);
  SDL_free(font_data);
}

static int size_index(unsigned int size){
  int i;

  for(i = 0; i < NUMSIZES - 1; i++)
    if(size <= sizes[i])
      return i;
  return NUMSIZES - 1;
}

/* Get the width of the string in logical pixels */
float text_width(const char *t, unsigned int size){
  stbtt_packedchar *pc = chars[size_index(size)];
  float		    w  = 0;

  for(; *t != 0; t++){
    int c = (unsigned char)*t - FIRSTCHAR;
    if(c >= 0 && c < NUMCHARS)
      w += pc[c].xadvance;
  }
  return w / baked_scale;
}

/* Print text with its baseline starting at (x, y) */
void text_print(float x, float y, unsigned int size, const char *t, color_t color){
  stbtt_packedchar	*pc;
  float			scale = graphics_pixel_scale();
  float			px, py = 0;

  /* Re-rasterize if the window has been resized */
  if(SDL_fabsf(scale - baked_scale) > 0.01f && bake_atlas(scale) != 0)
    return;

  pc = chars[size_index(size)];
  px = SDL_floorf(x * scale);
  graphics_bind_texture(atlas);

  for(; *t != 0; t++){
    stbtt_aligned_quad	q;
    int			c = (unsigned char)*t - FIRSTCHAR;

    if(c < 0 || c >= NUMCHARS)
      continue;

    stbtt_GetPackedQuad(pc, atlas_w, atlas_h, c, &px, &py, &q, 1);
    /* stb uses y-down coordinates around the baseline, flip them */
    graphics_textured_quad(q.x0 / scale, y - q.y1 / scale, q.x1 / scale, y - q.y0 / scale,
			   q.s0, q.t1, q.s1, q.t0, color);
  }
}

void text_print_centered(float cx, float y, unsigned int size, const char *t, color_t color){
  text_print(cx - text_width(t, size) / 2, y, size, t, color);
}
