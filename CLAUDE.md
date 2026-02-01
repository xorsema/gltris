# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```bash
make          # Build the project, outputs to bin/gltris
make clean    # Remove object files and executable
./bin/gltris  # Run the game
```

**Dependencies:** SDL1.2, OpenGL, FreeType2 (install via system package manager)

## Architecture

GLtris is a C99 Tetris clone using OpenGL for rendering, SDL for windowing/input, and FreeType2 for text.

### Module Structure

- **gltris.c** - Main loop and game state machine (STATE_SPLASH → STATE_GAME → STATE_PAUSE/STATE_GAMEOVER)
- **block.c** - Piece definitions, collision detection, wall kicks, ghost piece, hold functionality
- **graphics.c** - OpenGL 2D rendering, piece colors, grid and piece drawing
- **input.c** - SDL event handling, maps keys to player actions
- **game.c** - Scoring, level progression, piece randomizer pool
- **timer.c** - Linked-list timer system with pause support (controls fall speed)
- **text.c** - FreeType2 text rendering

### Key Globals

- `g_blockgrid[10][22]` - Static game field (pieces that have landed)
- `g_player` - Current piece state, position, rotation, input flags, hold piece
- `g_pool` - Piece randomizer with primary/secondary buffers
- `g_game` - Game meta-state (score, level, gamestate, running flag)
- `g_timers`, `g_fall_timer`, `g_hold_timer` - Timer management

### Grid Specifications

- Resolution: 480x480 (game grid left, side menu right)
- Grid: 10x22 blocks, top 2 rows hidden
- Block size: 24x24 pixels

### Piece System

7 piece types (I, J, L, O, S, T, Z) defined in block.c with 4 rotation states each. I and O pieces use 4x4 arrays, others use 3x3. The `piece_ptr_t` union handles both sizes.

### Game Flow

Input → Timer callbacks → Collision checks → Block placement → Row clearing → Scoring → Rendering

Fall speed decreases by 0.80x per level. Levels advance every 5 cleared rows.

## Controls

Arrow keys (movement), A/D (rotate), SPACE (hold piece), UP (hard drop), ESC (pause), ENTER (start/restart)
