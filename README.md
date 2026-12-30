# 2D Space Shooter

A 2D space-shooter game developed in C using the [Raylib](https://www.raylib.com/) graphics library. Pilot a spaceship, fight incoming enemies, collect power-ups, build scoring combos, and try to beat your high score.

## Screenshots

The following screenshots were captured from the running game.

![Gameplay screenshot 1](docs/screenshots/Screenshot%20From%202026-12-29%2023-43-05.png)

![Gameplay screenshot 2](docs/screenshots/Screenshot%20From%202026-12-29%2023-43-25.png)

![Gameplay screenshot 3](docs/screenshots/Screenshot%20From%202026-12-29%2023-44-37.png)

![Gameplay screenshot 4](docs/screenshots/Screenshot%20From%202026-12-29%2023-44-46.png)

## Features

- **Animated Star Field** — Moving star-field background.
- **Game States** — Main menu, gameplay, pause, and game-over screens.
- **Player Controls** — Move the spaceship and shoot projectiles.
- **Enemy System** — Enemy spawning and projectile collision detection.
- **Particle Effects** — Visual explosion effects.
- **Health and Difficulty** — Health system with increasing difficulty.
- **Combo Scoring** — Score multiplier system with up to 5x multiplier.
- **Power-ups** — Health repair and temporary triple-shot abilities.
- **Sound Effects** — Program-generated sound effects.
- **High-Score Tracking** — Save the highest score between game sessions.

## Controls

| Key | Action |
|---|---|
| Enter | Start or replay the game |
| A / Left Arrow | Move left |
| D / Right Arrow | Move right |
| Space | Shoot |
| P | Pause or resume |
| Esc | Quit the game |

## Technologies Used

| Technology | Purpose |
|---|---|
| C | Game development |
| Raylib | Graphics, input, and audio |
| GCC | Compilation |
| Linux | Build and run environment |

## Project Structure

```text
2d-space-shooter/
├── docs/
│   └── screenshots/
│       ├── Screenshot From 2026-12-29 23-43-05.png
│       ├── Screenshot From 2026-12-29 23-43-25.png
│       ├── Screenshot From 2026-12-29 23-44-37.png
│       └── Screenshot From 2026-12-29 23-44-46.png
├── Group01_gui.c
├── .gitignore
└── README.md
```

## Requirements

Before building the game, make sure you have:

- GCC or another compatible C compiler.
- Raylib installed and configured.
- A desktop environment that supports graphical windows.

## Building the Game

On Linux, open a terminal in the project directory and compile the source code:

```bash
gcc Group01_gui.c -o shooter_gui -lraylib -lm
```

Depending on your Raylib installation, additional compiler or linker flags may be required.

## Running the Game

After successful compilation, start the game with:

```bash
./shooter_gui
```

## High-Score Storage

The game stores the high score in a file named `highscore.txt` in its working directory.

This is a runtime file and is excluded from version control through `.gitignore`.

## Dependency

This project uses [Raylib](https://www.raylib.com/), a library for developing games in C and C++.

## Author

**Tamjid-Rsham**

GitHub: [Tamjid-Rsham](https://github.com/Tamjid-Rsham)
