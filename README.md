# TMadventure

TMadventure is a C++ adventure game currently built as a Windows console application. It features two-player exploration, file-based level loading, object interactions, puzzles, and visibility mechanics.

## Project Overview

The game places two players in a console-rendered adventure world made from text-map files. Players navigate rooms, collect and drop items, solve riddles, trigger switches, open doors, use bombs, and progress through a sequence of maps.

The codebase is designed as a portfolio-friendly C++ project that demonstrates:

- Object-oriented gameplay entities and interactions.
- Runtime map loading from external files.
- Two-player input handling.
- Console rendering using Windows APIs.
- Save/load style infrastructure through recorded input steps and result events.
- Fog-of-war and visibility behavior for dark rooms.

## Platform Support

The project currently targets Windows only. It uses Windows console APIs and headers, including `windows.h` and `conio.h`, for console rendering, cursor control, keyboard input, timing, and sound-related behavior.

The current CMake configuration intentionally stops on non-Windows platforms with a `WIN32` check. macOS and Linux support would require replacing or abstracting the Windows-specific console and input APIs.

## Features

- Two-player cooperative console gameplay.
- File-driven maps loaded from the `Maps/` directory.
- Keys and doors for room progression.
- Bombs with placement and countdown behavior.
- Switches, pressure plates, and toggles.
- Riddles and puzzle validation from `riddles.txt`.
- Pushable blocks and obstacles.
- Torches and fog-of-war visibility mechanics.
- Status bar with player state.
- Optional color and sound settings from the main menu.
- Save/load style recording files:
  - `adv-world.steps`
  - `adv-world.result`

## Game Controls

### Menu

- Arrow keys: move through menu options.
- Enter: select the highlighted option.
- `1`: start a new game.
- `8`: show instructions.
- `9` or Esc: exit.

### Player 1

- `W`: move up.
- `A`: move left.
- `S`: move down.
- `D`: move right.
- `X`: stay in place.
- `E`: drop the currently held item.

### Player 2

- `I`: move up.
- `J`: move left.
- `K`: move down.
- `L`: move right.
- `M`: stay in place.
- `O`: drop the currently held item.

### General

- `H`: pause.
- Esc: quit the current game.

## Object-Oriented Design

The project is organized around small gameplay-focused classes:

- `Game` coordinates the main loop, room transitions, input, rendering, and gameplay state.
- `Player` handles movement, inventory, health, item use, and player-specific state.
- `GameObject` provides a shared interface for interactive objects.
- `ObjectFactory` creates game objects from map tile characters.
- `Room` stores map data and room links.
- `MapLoader` loads map files and map-list definitions.
- `Screen` handles console rendering and visual updates.
- `VisionSystem` computes fog-of-war visibility.
- `Puzzle`, `Riddle`, and `RiddleLoader` support puzzle and riddle gameplay.
- `StepsRecorder`, `StepsLoader`, and `ResultsRecorder` support save/load style recording infrastructure.

This structure keeps game entities, loading, rendering, and recording responsibilities separated while preserving the simplicity of a console-game architecture.

## Project Structure

```text
.
├── README.md
├── CMakeLists.txt
├── main.cpp
├── Game.cpp / Game.h
├── Player.cpp / Player.h
├── InputManager.cpp / InputManager.h
├── Screen.cpp / Screen.h
├── StatusBar.cpp / StatusBar.h
├── Sound.cpp / Sound.h
├── Direction.cpp / Direction.h
├── Point.cpp / Point.h
├── utils.cpp / utils.h
├── GameObject.h
├── ObjectFactory.cpp / ObjectFactory.h
├── ObjectManager.cpp
├── Bomb.cpp / Bomb.h
├── Door.cpp / Door.h
├── Key.cpp / Key.h
├── PushableBlock.cpp / PushableBlock.h
├── Riddle.cpp / Riddle.h
├── Spring.cpp / Spring.h
├── Switch.cpp / Switch.h
├── Torch.cpp / Torch.h
├── MapLoader.cpp / MapLoader.h
├── RiddleLoader.cpp / RiddleLoader.h
├── VisionSystem.cpp / VisionSystem.h
├── StepsRecorder.cpp / StepsRecorder.h
├── StepsLoader.cpp / StepsLoader.h
├── ResultsRecorder.cpp / ResultsRecorder.h
├── menu.cpp / menu.h
├── Maps/
│   ├── maps.list
│   ├── map_1.txt
│   ├── map_2.txt
│   └── map_3.txt
└── riddles.txt
```

Additional headers define shared types and lightweight objects, including `GameMode.h`, `InputAction.h`, `Obstacle.h`, `Room.h`, `Settings.h`, `Wall.h`, and `ResultEvent.h`. Generated or local artifacts such as `build/`, `*.exe`, `*.o`, `*.steps`, and `*.result` are intentionally omitted from this overview.

## Build Instructions (CMake)

Build on Windows with CMake 3.16 or newer and a C++17-capable compiler. The current `CMakeLists.txt` defines one executable target named `TMadventure`, requires C++17, and rejects non-Windows builds.

### Configure

```powershell
cmake -S . -B build
```

### Build

```powershell
cmake --build build --config Release
```

The CMake build copies `Maps/` and `riddles.txt` next to the executable after compilation so the game can load its runtime data files.

## How to Run

After building, run the executable from the build output directory:

```powershell
.\build\Release\TMadventure.exe
```

Depending on the CMake generator, the executable may also be located directly under `build/` or another configuration-specific folder.

The game also supports command-line modes:

```powershell
.\build\Release\TMadventure.exe -save
.\build\Release\TMadventure.exe -load
.\build\Release\TMadventure.exe -load -silent
```

## Maps and Riddles

Maps are stored in the `Maps/` directory and loaded through `Maps/maps.list`. Each entry defines a room order and can optionally include an explicit room ID:

```text
1|map_1.txt
2|map_2.txt
3|map_3.txt
```

Riddles are stored in `riddles.txt` using a pipe-delimited format:

```text
roomId|question|answer1|answer2|answer3|answer4|correctIndex
```

The `correctIndex` value is zero-based, so valid answers are indexed from `0` to `3`.

## Screenshots

Screenshots can be added here in a future `docs/screenshots/` folder to show:

- Main menu.
- Two-player gameplay.
- Fog-of-war visibility.
- Riddle interaction.
- Map progression.

## Future Improvements

- Add automated tests for map parsing, riddle loading, and object interactions.
- Add cross-platform support through a console abstraction layer or an `ncurses` backend.
- Improve in-game instructions so they always match the active input bindings.
- Add a dedicated screenshots folder with sample gameplay captures.
- Expand map content and puzzle variety.
- Add clearer separation between rendering, game state, and input polling.
- Document the map tile legend for easier level creation.
