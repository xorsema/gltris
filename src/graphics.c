#include <stdio.h>
#include <SDL3/SDL.h>

#include "gl.h"
#include "graphics.h"
#include "text.h"
#include "block.h"
#include "game.h"
#include "gltris.h"

#define MAXVERTS 6144	/* Vertices in the batch before it has to be flushed */
#define FRAMEMS 16	/* Frame time to aim for when vsync isn't available */

typedef struct vertex{
  float	  x, y;
  float	  u, v;	  /* u < 0 means untextured */
  color_t color;
} vertex_t;

/* table of colors, indexed by piece ID, 0 being for NULL value */
const color_t g_piece_colors[] = {
  {   0,   0,   0, 255 }, // NULL
  {  62, 198, 224, 255 }, // cyan I
  {  59, 111, 224, 255 }, // blue J
  { 240, 154,  44, 255 }, // orange L
  { 242, 210,  60, 255 }, // yellow O
  {  82, 196,  74, 255 }, // green S
  { 166,  79, 214, 255 }, // purple T
  { 224,  69,  62, 255 }  // red Z
};

static const color_t bg_color	  = {   8,   8,  14, 255 };
static const color_t well_color	  = {  18,  18,  28, 255 };
static const color_t gridline_color = {  30,  30,  44, 255 };
static const color_t border_color = {  90,  90, 120, 255 };
static const color_t label_color  = { 150, 150, 180, 255 };
static const color_t white	  = { 255, 255, 255, 255 };

static const char *vertex_src =
  "#version 330 core\n"
  "in vec2 a_pos;\n"
  "in vec2 a_uv;\n"
  "in vec4 a_color;\n"
  "uniform vec2 u_view;\n"
  "out vec2 v_uv;\n"
  "out vec4 v_color;\n"
  "void main(){\n"
  "  v_uv = a_uv;\n"
  "  v_color = a_color;\n"
  "  gl_Position = vec4(a_pos / u_view * 2.0 - 1.0, 0.0, 1.0);\n"
  "}\n";

static const char *fragment_src =
  "#version 330 core\n"
  "in vec2 v_uv;\n"
  "in vec4 v_color;\n"
  "uniform sampler2D u_tex;\n"
  "out vec4 frag;\n"
  "void main(){\n"
  "  float t = texture(u_tex, v_uv).r;\n"
  "  float a = v_uv.x < 0.0 ? 1.0 : t;\n"
  "  frag = vec4(v_color.rgb, v_color.a * a);\n"
  "}\n";

static SDL_Window	*window;
static SDL_GLContext	context;
static GLuint		program, vao, vbo;
static GLint		view_loc;
static vertex_t		verts[MAXVERTS];
static int		nverts;
static float		pixel_scale = 1.0f;
static bool		vsync;
static uint64_t		frame_start;
static bool		want_screenshot;

static GLuint compile_shader(GLenum type, const char *src){
  GLuint s = glCreateShader(type);
  GLint	 ok;

  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if(!ok){
    char log[1024];
    glGetShaderInfoLog(s, sizeof(log), NULL, log);
    SDL_Log("Shader compile failed: %s", log);
    glDeleteShader(s);
    return 0;
  }
  return s;
}

static int create_program(void){
  GLuint vs, fs;
  GLint	 ok;

  if((vs = compile_shader(GL_VERTEX_SHADER, vertex_src)) == 0)
    return 1;
  if((fs = compile_shader(GL_FRAGMENT_SHADER, fragment_src)) == 0)
    return 1;

  program = glCreateProgram();
  glAttachShader(program, vs);
  glAttachShader(program, fs);
  glBindAttribLocation(program, 0, "a_pos");
  glBindAttribLocation(program, 1, "a_uv");
  glBindAttribLocation(program, 2, "a_color");
  glLinkProgram(program);
  glDeleteShader(vs);
  glDeleteShader(fs);

  glGetProgramiv(program, GL_LINK_STATUS, &ok);
  if(!ok){
    char log[1024];
    glGetProgramInfoLog(program, sizeof(log), NULL, log);
    SDL_Log("Shader link failed: %s", log);
    return 1;
  }

  glUseProgram(program);
  glUniform1i(glGetUniformLocation(program, "u_tex"), 0);
  view_loc = glGetUniformLocation(program, "u_view");
  glUniform2f(view_loc, WWIDTH, WHEIGHT);
  return 0;
}

/* Pick a window size that fills most of the screen's height */
static void default_window_size(int *w, int *h){
  SDL_Rect usable;
  float	   scale = 1.0f;

  if(SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &usable))
    scale = (usable.h * 0.85f) / WHEIGHT;
  if(scale < 1.0f)
    scale = 1.0f;

  *w = (int)(WWIDTH * scale);
  *h = (int)(WHEIGHT * scale);
}

/* Sets up the window, OpenGL context and renderer */
int graphics_init(void){
  int w, h;

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

  default_window_size(&w, &h);
  window = SDL_CreateWindow(TITLETXT, w, h, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
  if(window == NULL){
    SDL_Log("Couldn't create window: %s", SDL_GetError());
    return 1;
  }
  SDL_SetWindowMinimumSize(window, WWIDTH / 2, WHEIGHT / 2);

  if((context = SDL_GL_CreateContext(window)) == NULL){
    SDL_Log("Couldn't create an OpenGL 3.3 context: %s", SDL_GetError());
    return 1;
  }
  if(gl_load() != 0)
    return 1;
  SDL_Log("OpenGL %s", (const char*)glGetString(GL_VERSION));

  vsync = SDL_GL_SetSwapInterval(1);

  if(create_program() != 0)
    return 1;

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);
  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(verts), NULL, GL_STREAM_DRAW);
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void*)offsetof(vertex_t, x));
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(vertex_t), (void*)offsetof(vertex_t, u));
  glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(vertex_t), (void*)offsetof(vertex_t, color));

  glDisable(GL_DEPTH_TEST); /* We don't need this for 2d */
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glActiveTexture(GL_TEXTURE0);

  return 0;
}

void graphics_shutdown(void){
  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
  glDeleteProgram(program);
  SDL_GL_DestroyContext(context);
  SDL_DestroyWindow(window);
}

void graphics_toggle_fullscreen(void){
  bool fs = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
  SDL_SetWindowFullscreen(window, !fs);
}

/* How many real pixels one logical pixel covers this frame */
float graphics_pixel_scale(void){
  return pixel_scale;
}

/* Set up the frame for drawing, letterboxing the logical resolution into the window */
void graphics_begin_frame(void){
  int	pw, ph;
  int	vw, vh;

  frame_start = SDL_GetTicks();

  SDL_GetWindowSizeInPixels(window, &pw, &ph);
  pixel_scale = SDL_min((float)pw / WWIDTH, (float)ph / WHEIGHT);
  if(pixel_scale <= 0)
    pixel_scale = 1.0f;
  vw = (int)(WWIDTH * pixel_scale);
  vh = (int)(WHEIGHT * pixel_scale);

  glViewport(0, 0, pw, ph);
  glClearColor(0, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT);

  glViewport((pw - vw) / 2, (ph - vh) / 2, vw, vh);
  glEnable(GL_SCISSOR_TEST);
  glScissor((pw - vw) / 2, (ph - vh) / 2, vw, vh);
  glClearColor(bg_color.r / 255.0f, bg_color.g / 255.0f, bg_color.b / 255.0f, 1);
  glClear(GL_COLOR_BUFFER_BIT);
}

void graphics_flush(void){
  if(nverts == 0)
    return;

  glUseProgram(program);
  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(verts), NULL, GL_STREAM_DRAW); /* Orphan the old buffer */
  glBufferSubData(GL_ARRAY_BUFFER, 0, nverts * sizeof(vertex_t), verts);
  glDrawArrays(GL_TRIANGLES, 0, nverts);
  nverts = 0;
}

/* Ask for the current frame to be saved to the user's pictures folder */
void graphics_screenshot(void){
  want_screenshot = true;
}

static void save_screenshot(void){
  SDL_Surface	*s;
  const char	*dir;
  char		path[1024];
  int		pw, ph, y;

  SDL_GetWindowSizeInPixels(window, &pw, &ph);
  if((s = SDL_CreateSurface(pw, ph, SDL_PIXELFORMAT_RGBA32)) == NULL)
    return;

  /* GL rows start at the bottom, so read them in upside down */
  glPixelStorei(GL_PACK_ALIGNMENT, 1);
  for(y = 0; y < ph; y++)
    glReadPixels(0, ph - 1 - y, pw, 1, GL_RGBA, GL_UNSIGNED_BYTE, (uint8_t*)s->pixels + y * s->pitch);

  if((dir = SDL_GetUserFolder(SDL_FOLDER_PICTURES)) == NULL)
    dir = SDL_GetBasePath();
  SDL_snprintf(path, sizeof(path), "%sgltris-%llu.bmp", dir, (unsigned long long)SDL_GetTicks());
  if(SDL_SaveBMP(s, path))
    SDL_Log("Saved screenshot to %s", path);
  SDL_DestroySurface(s);
}

void graphics_end_frame(void){
  uint64_t elapsed;

  graphics_flush();
  glDisable(GL_SCISSOR_TEST);
  if(want_screenshot){
    save_screenshot();
    want_screenshot = false;
  }
  SDL_GL_SwapWindow(window);

  /* Don't spin the CPU if vsync isn't doing the waiting for us */
  elapsed = SDL_GetTicks() - frame_start;
  if(!vsync && elapsed < FRAMEMS)
    SDL_Delay(FRAMEMS - elapsed);
}

void graphics_bind_texture(unsigned int tex){
  graphics_flush();
  glBindTexture(GL_TEXTURE_2D, tex);
}

static void push_vertex(float x, float y, float u, float v, color_t c){
  vertex_t *p = &verts[nverts++];

  p->x = x;
  p->y = y;
  p->u = u;
  p->v = v;
  p->color = c;
}

/* Textured quad, (x0, y0) is the bottom left corner */
void graphics_textured_quad(float x0, float y0, float x1, float y1,
			    float u0, float v0, float u1, float v1, color_t c){
  if(nverts + 6 > MAXVERTS)
    graphics_flush();

  push_vertex(x0, y0, u0, v0, c);
  push_vertex(x1, y0, u1, v0, c);
  push_vertex(x1, y1, u1, v1, c);
  push_vertex(x0, y0, u0, v0, c);
  push_vertex(x1, y1, u1, v1, c);
  push_vertex(x0, y1, u0, v1, c);
}

/* Solid quad with a vertical gradient */
void graphics_quad(float x, float y, float w, float h, color_t top, color_t bottom){
  if(nverts + 6 > MAXVERTS)
    graphics_flush();

  push_vertex(x,     y,     -1, 0, bottom);
  push_vertex(x + w, y,     -1, 0, bottom);
  push_vertex(x + w, y + h, -1, 0, top);
  push_vertex(x,     y,     -1, 0, bottom);
  push_vertex(x + w, y + h, -1, 0, top);
  push_vertex(x,     y + h, -1, 0, top);
}

static void solid_quad(float x, float y, float w, float h, color_t c){
  graphics_quad(x, y, w, h, c, c);
}

static color_t shade(color_t c, float f, uint8_t alpha){
  color_t r;

  r.r = (uint8_t)SDL_clamp(c.r * f, 0, 255);
  r.g = (uint8_t)SDL_clamp(c.g * f, 0, 255);
  r.b = (uint8_t)SDL_clamp(c.b * f, 0, 255);
  r.a = alpha;
  return r;
}

/* A rectangular outline drawn just outside the given area */
static void frame(float x, float y, float w, float h, float t, color_t c){
  solid_quad(x - t, y - t, w + 2*t, t, c);
  solid_quad(x - t, y + h, w + 2*t, t, c);
  solid_quad(x - t, y, t, h, c);
  solid_quad(x + w, y, t, h, c);
}

/* Render a block in an arbitrary location on the screen */
static void render_block(float x, float y, float size, uint8_t type, bool ghost){
  color_t c = g_piece_colors[type];
  float	  b = size / 12.0f; /* bevel width */

  if(ghost){
    solid_quad(x, y, size, size, shade(c, 1.0f, GHOSTALPHA / 2));
    frame(x + b, y + b, size - 2*b, size - 2*b, b, shade(c, 1.0f, GHOSTALPHA * 2));
    return;
  }

  solid_quad(x, y, size, size, shade(c, 0.5f, 255));
  graphics_quad(x + b, y + b, size - 2*b, size - 2*b, shade(c, 1.2f, 255), shade(c, 0.85f, 255));
}

/* Render a piece with the bottom left of its box at (x, y) */
static void render_piece(float x, float y, float size, unsigned int type, unsigned int rot, bool ghost){
  int i, j;
  int max = get_piece_size(type);

  for(j = 0; j < max; j++){
    for(i = 0; i < max; i++){
      if(get_block(type, rot, i, j) != 0)
	render_block(x + i*size, y + j*size, size, type, ghost);
    }
  }
}

/* Render a piece in its spawn rotation, centered on (cx, cy) */
static void render_piece_centered(float cx, float cy, float size, unsigned int type){
  int i, j;
  int max = get_piece_size(type);
  int minx = max, maxx = -1, miny = max, maxy = -1;

  for(j = 0; j < max; j++){
    for(i = 0; i < max; i++){
      if(get_block(type, 0, i, j) != 0){
	minx = SDL_min(minx, i);
	maxx = SDL_max(maxx, i);
	miny = SDL_min(miny, j);
	maxy = SDL_max(maxy, j);
      }
    }
  }
  if(maxx < 0)
    return;

  render_piece(cx - (minx + maxx + 1) * size / 2,
	       cy - (miny + maxy + 1) * size / 2,
	       size, type, 0, false);
}

/* Render the well, its grid lines and the blocks already placed */
void graphics_render_field(void){
  int	  i, j;
  float	  w = GRIDSZX * BLOCKSIZE;
  float	  h = VISIBLEROWS * BLOCKSIZE;

  solid_quad(FIELDX, FIELDY, w, h, well_color);
  for(i = 1; i < GRIDSZX; i++)
    solid_quad(FIELDX + i*BLOCKSIZE, FIELDY, 1, h, gridline_color);
  for(j = 1; j < VISIBLEROWS; j++)
    solid_quad(FIELDX, FIELDY + j*BLOCKSIZE, w, 1, gridline_color);
  frame(FIELDX, FIELDY, w, h, 2, border_color);

  /* Hide the stack while paused */
  if(g_game.gamestate == STATE_PAUSE)
    return;

  /* Blocks in the hidden rows are drawn above the well */
  for(i = 0; i < GRIDSZX; i++){
    for(j = 0; j < GRIDSZY; j++){
      uint8_t b = g_blockgrid[i][j];
      if(b != 0)
	render_block(FIELDX + i*BLOCKSIZE, FIELDY + j*BLOCKSIZE, BLOCKSIZE, b, false);
    }
  }
}

/* Render the player piece, which is separate from other pieces already placed */
void graphics_render_player(void){
  if(g_player.type == NULL_PIECE)
    return;

  render_piece(FIELDX + g_player.x*BLOCKSIZE, FIELDY + g_player.y*BLOCKSIZE, BLOCKSIZE,
	       g_player.type, g_player.rotation, false);
}

void graphics_render_ghost_piece(void){
  if(g_player.type == NULL_PIECE)
    return;

  render_piece(FIELDX + g_player.x*BLOCKSIZE, FIELDY + get_ghost_y()*BLOCKSIZE, BLOCKSIZE,
	       g_player.type, g_player.rotation, true);
}

/* A labelled box in the side panel, returns the box's vertical center */
static float panel_box(float top, float h, const char *label){
  float x = PANELX + 2;
  float w = PANELW - 4;

  text_print_centered(PANELX + PANELW / 2.0f, top - TEXT_SMALL, TEXT_SMALL, label, label_color);
  top -= TEXT_SMALL + 8;
  solid_quad(x, top - h, w, h, well_color);
  frame(x, top - h, w, h, 2, border_color);
  return top - h / 2;
}

static void panel_stat(float top, const char *label, unsigned int value){
  char buf[32];
  float cx = PANELX + PANELW / 2.0f;

  snprintf(buf, sizeof(buf), "%u", value);
  text_print_centered(cx, top - TEXT_SMALL, TEXT_SMALL, label, label_color);
  text_print_centered(cx, top - TEXT_SMALL - 8 - TEXT_MEDIUM, TEXT_MEDIUM, buf, white);
}

/* Next queue, hold piece, and score */
void graphics_render_side_panel(void){
  float	       top = FIELDY + VISIBLEROWS * BLOCKSIZE;
  float	       cx  = PANELX + PANELW / 2.0f;
  float	       cy;
  unsigned int i;

  cy = panel_box(top, 150, "NEXT");
  if(g_game.gamestate != STATE_SPLASH){
    render_piece_centered(cx, cy + 46, 22, peek_piece(0));
    for(i = 1; i < NEXTCOUNT; i++)
      render_piece_centered(cx, cy + 38 - i*42, 16, peek_piece(i));
  }

  cy = panel_box(top - 190, 72, "HOLD");
  if(g_player.hold_type != NULL_PIECE){
    render_piece_centered(cx, cy, BLOCKSIZE, g_player.hold_type);
    if(!g_player.can_hold) /* Grey it out until it can be used again */
      solid_quad(PANELX + 2, cy - 36, PANELW - 4, 72, shade(well_color, 1.0f, 170));
  }

  panel_stat(top - 310, "SCORE", g_game.score);
  panel_stat(top - 370, "LEVEL", g_game.level);
  panel_stat(top - 430, "LINES", g_game.rows_cleared);
}

/* Dim the well and show text for the menus */
void graphics_render_overlay(void){
  char	buf[64];
  float	cx = FIELDX + GRIDSZX * BLOCKSIZE / 2.0f;
  float	cy = FIELDY + VISIBLEROWS * BLOCKSIZE / 2.0f;
  float	y;

  switch(g_game.gamestate){
  case STATE_SPLASH:
    text_print_centered(cx, cy + 120, TEXT_LARGE, TITLETXT, white);
    text_print_centered(cx, cy + 80, TEXT_SMALL, SPLASHTXT, label_color);
    y = cy + 10;
    text_print_centered(cx, y,	     TEXT_SMALL, "LEFT RIGHT  Move", white);
    text_print_centered(cx, y -= 24, TEXT_SMALL, "DOWN  Soft drop", white);
    text_print_centered(cx, y -= 24, TEXT_SMALL, "UP  Hard drop", white);
    text_print_centered(cx, y -= 24, TEXT_SMALL, "A D or Z X  Rotate", white);
    text_print_centered(cx, y -= 24, TEXT_SMALL, "SPACE or C  Hold", white);
    text_print_centered(cx, y -= 24, TEXT_SMALL, "ESC  Pause", white);
    text_print_centered(cx, y -= 24, TEXT_SMALL, "F11  Fullscreen", white);
    break;

  case STATE_PAUSE:
    text_print_centered(cx, cy + 10, TEXT_MEDIUM, PAUSETXT, white);
    text_print_centered(cx, cy - 30, TEXT_SMALL, PAUSEHINTTXT, label_color);
    break;

  case STATE_GAMEOVER:
    solid_quad(FIELDX, FIELDY, GRIDSZX * BLOCKSIZE, VISIBLEROWS * BLOCKSIZE, shade(well_color, 1.0f, 200));
    text_print_centered(cx, cy + 30, TEXT_MEDIUM, GAMEOVERTXT, white);
    snprintf(buf, sizeof(buf), SCORETXT, g_game.score);
    text_print_centered(cx, cy - 10, TEXT_SMALL, buf, white);
    text_print_centered(cx, cy - 50, TEXT_SMALL, NEWGAMETXT, label_color);
    break;

  default:
    break;
  }
}
