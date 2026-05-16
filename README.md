# Snake Game

C++ Snake game built as BSCS coursework at FAST NUCES Lahore. The game uses SFML for graphics and includes multiple play modes, high scores, save/restore support, configurable snake color, and custom wall placement.

## Features

- Endless mode with screen wrapping.
- Level mode with predefined wall layouts and increasing difficulty.
- Custom mode with interactive wall placement and speed selection.
- High-score persistence for endless, level, and custom modes.
- Save and restore game state.
- Keyboard controls using `W`, `A`, `S`, and `D`.

## Tech Stack

- C++
- SFML
- Code::Blocks project file

## Controls

| Action | Key |
| --- | --- |
| Move up | `W` |
| Move left | `A` |
| Move down | `S` |
| Move right | `D` |
| Save game | `P` |
| Place/remove custom wall | `Enter` |

## Project Files

```text
main.cpp                    Game logic and SFML rendering
Programming_Final.cbp       Code::Blocks project file
cb.bmp                      Project asset
```

Runtime files such as `highscores.txt`, `savegame.txt`, `bin/`, and `obj/` are intentionally ignored.

## Build Notes

The included Code::Blocks project expects SFML to be installed at:

```text
C:/SFML-2.0
```

Open `Programming_Final.cbp` in Code::Blocks, confirm the SFML include/library paths, then build the Debug or Release target.

## Author

Muhammad Faizan Ali, BSCS student at FAST NUCES Lahore.
