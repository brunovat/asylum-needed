# Asylum Needed

A turn-based, roguelike, dungeon crawler for the terminal, written in C++20.

You are a psychiatric patient trapped in a horror hospital. Your illness is your power. Fight your way past nurses and staff, keep your sanity in check, and escape.

![Gameplay](docs/gameplay.png)

## Features

- **Procedurally generated dungeons**: three levels of 5–7 rooms each, grown as a tree from the start room, with extra connections between neighboring rooms and a boss room guarding the way up.
- **Special rooms**: lore, treasure, boss and end rooms.
- **Turn-based combat** with speed-based turn order, dodge chance and levelling.
- **Sanity system**: your sanity changes during the run and unlocks or punishes you (Psychosis, Insane).
- **Status effects**: strength, weakness, regeneration, poison, slowness and more, with durations.
- **Items**: bandages, morphine, pills, antidote, sedatives, adrenaline and a mystery syringe.
- **Fog-of-war map**: rooms are revealed as you explore.
- **Map export**: each dungeon is exported as a Graphviz graph, used to test and debug the generator.

![A generated dungeon](docs/map.png)

## Build and run

Requires a C++20 compiler and CMake. Graphviz (`dot`) is optional, used for the map export.

    cmake -S . -B build
    cmake --build build
    ./build/asylum-needed

## Status

The core game loop is complete: explore, fight, loot, level up, beat the boss, escape. One player class (Schizophrenic), one enemy (Nurse) and one boss (Head Nurse) are implemented; more classes and bosses were planned. See the post-mortem below for what I learned and what I'd change.

## Post-mortem

I started this project to learn the basics of C++ and game programming, and I think I achieved that. The game isn't finished and a lot could be improved, but it uses several game programming patterns and taught me a lot about pointers, memory and architecture.

### What I'm proudest of

The dungeon generate is the feature I am most proud in having implemented. I based it on the lock-and-key algorithm from [this devlog](https://web.archive.org/web/20191207111749/https://bytten-studio.com/devlog/2012/11/30/lock-and-key-puzzle-generation/) by Bytten Studio and adapted it to my game.

Each level grows as a tree of rooms from the start room, then gets extra connections between neighbouring rooms, with a boss room guarding the way up.
Debugging it taught me the most: I commented everything out and re-enabled it one step at a time until each part worked.

### What went wrong

- **Scope.** My ideas grew faster than my time and skills. I planned 5 player classes and several bosses, and implemented 1 class, 1 enemy and 1 boss. Cutting them was the right call: the core loop works, and I'd rather have a small finished game than a big broken one.
- **Bugs I found later:** special rooms are meant to be a 1-in-5 chance but always spawn (the random check is always true), and deleting a room only unlinks one neighbour, which can leave dangling pointers.
- **Memory:** rooms, enemies and the map are created with `new` and never freed.

### What I'd change next time

- Use `unique_ptr` (or actually free the memory)
- Set up random number generation once and reuse it, instead of creating it each time.
- Try the component pattern, for input handling and for entities instead of a deep class tree (It might be over-engineering at this size, but it's worth learning well).
- Use brace initialisation where it makes things easier to read.

## AI usage

I used ChatGPT as a learning and debugging tool while building this, my first C++ project:

- **Concepts:** explaining C++, OOP, pointers, memory management, graph theory and procedural generation.
- **Algorithm discussion:** talking through approaches to map generation (tree-based growth, graph connections, special rooms, dead ends). The generation algorithm itself was designed, implemented and debugged by me.
- **Debugging:** explaining unexpected behaviour and giving hints, with the aim of solving problems myself.
- **Some code:** selected helpers, including the Graphviz export, map-generation test utilities, and parts of the exploration UI and map rendering.
- **Design and planning:** discussing class responsibilities, scope and priorities.

The core of the game (gameplay systems, procedural generation, combat, entities, rooms and overall architecture) was written, integrated and tested by me.

## License

MIT