# Space Game

A 2D arcade-style space shooter built with **C++** and **SFML**. The player controls a spaceship, fights enemies, avoids collisions, and tries to achieve the highest score possible.

This project was built to practice game development in C++, including object-oriented programming, game loops, state management, collision detection, and real-time input handling.

## Gameplay

- Control the player spaceship and move around the game window.
- Shoot lasers to destroy enemies.
- Avoid colliding with enemies.
- Earn points by destroying enemies.
- Survive as long as possible and achieve a high score.

## Features

- State-based game architecture
- Splash screen
- Main menu
- Gameplay state
- Game-over screen displaying the final score
- Player movement
- Enemy movement
- Laser projectiles
- Collision detection between lasers and enemies
- Collision detection between the player and enemies
- Score tracking
- Delta-time-based movement
- Keyboard and event-based input handling

## Gameplay Demo

[![Gameplay Demo](https://img.youtube.com/vi/oLWzxLBJ1k0/hqdefault.jpg)](https://youtu.be/oLWzxLBJ1k0)

## Controls

| Key | Action |
|---|---|
| W / A / S / D | Move player |
| Left Mouse Click | Shoot |
## Technologies

- **C++**
- **SFML** – Graphics, window management, input, and game rendering
- **CMake** – Build system
- **Linux / Debian** – Development environment

## Project Structure

```text
.
├── CMakeLists.txt
├── assets/
├── src/
└── include/
```

## Architecture

The game uses a state-based architecture to separate different sections of the game.

### State Machine

A state machine manages transitions between the different game states. States are managed using a stack, allowing states to be pushed, popped, or replaced as the game progresses.

Current states include:

- **Splash State** – Initial screen displayed when the game launches.
- **Main Menu State** – Allows the player to start the game.
- **Gameplay State** – Handles player movement, enemies, projectiles, collisions, and scoring.
- **Game Over State** – Displays the final score and provides options to exit or return to the menu.

### Game Context

A shared `GameContext` provides access to commonly used game resources, including:

- Render window
- State machine
- Asset manager

This allows game states to access shared resources without needing to recreate them.

### Game Loop

The game runs using a standard game loop:

1. Process input events.
2. Handle player input.
3. Update game objects.
4. Calculate movement using delta time.
5. Detect collisions.
6. Render the current state.

Delta time is used to ensure movement is independent of frame rate.

## Building and Running

### Prerequisites

- C++ compiler supporting C++17 or later
- CMake
- SFML
- Linux environment with graphical display support

### Build

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git
cd YOUR_REPOSITORY
```

Create the build directory and configure the project:

```bash
cmake -S . -B build
```

Compile:

```bash
cmake --build build
```

Run the game:

```bash
./build/YOUR_EXECUTABLE_NAME
```

### Assets & Configurateion

Some asset paths are currently placeholders and need to be configured before running the game.

Update the asset difinitions in the project to point to the correct image files and fonts located:

/include/definitions.hpp

## Development Environment

This project is currently developed using:

- Windows 10
- Debian running under Windows Subsystem for Linux (WSL)
- C++
- SFML
- CMake
- Neovim

## Future Improvements

- Additional enemy types
- Improved animations and visual effects
- Sound effects and music
- High-score system
- Difficulty progression
- Improved menus and UI
- Additional gameplay mechanics

---

Created as a personal C++ game development project to explore game programming and software design.
