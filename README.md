
# 2D Space Shooter

A graphical 2D space-shooter game written in C using the Raylib library. Control a spaceship, fight incoming enemies, collect power-ups, build combo multipliers, and try to beat your high score.

## Features

- Animated star-field background
- Main menu, gameplay, pause, and game-over screens
- Player movement and continuous shooting
- Enemy spawning and projectile collision detection
- Particle explosion effects
- Health system and increasing difficulty
- Combo scoring with up to a 5x multiplier
- Health-repair and temporary triple-shot power-ups
- Program-generated sound effects
- High-score saving between game sessions

## Controls

| Key | Action |
|---|---|
| Enter | Start or replay |
| A / Left Arrow | Move left |
| D / Right Arrow | Move right |
| Space | Shoot |
| P | Pause or resume |
| Esc | Quit |

## Screenshots

The following screenshots were captured from the running game.

![Game screenshot 1](docs/screenshots/Screenshot%20From%202026-12-29%2023-43-05.png)

![Game screenshot 2](docs/screenshots/Screenshot%20From%202026-12-29%2023-43-25.png)

![Game screenshot 3](docs/screenshots/Screenshot%20From%202026-12-29%2023-44-37.png)

![Game screenshot 4](docs/screenshots/Screenshot%20From%202026-12-29%2023-44-46.png)

## Requirements

- GCC or another compatible C compiler
- Raylib installed and configured
- A desktop environment that supports graphical windows

## Build

On Linux, compile the game with:

```bash
gcc Group01_gui.c -o shooter_gui -lraylib -lm
```

Depending on your Raylib installation, additional linker flags may be required.

## Run

After successful compilation, run:

```bash
./shooter_gui
```

## High Score

The game stores the high score in `highscore.txt` in its working directory. This runtime file is excluded from Git.

## Dependency

This project uses [Raylib](https://www.raylib.com/), a library for developing games in C and C++.
