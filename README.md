# Gusfood-restaurant

This project is a restaurant game where the player has to make food as fast as possible.

## How to play

Customers order dishes at the top of the screen. You have 3 minutes to serve as many of them as you can.

1. Take an ingredient from a crate.
2. Chop vegetables on a board (stay next to it) and cook steaks on a stove. Do not forget them: they burn!
3. Gather the prepared ingredients on a plate, in the middle of the kitchen. Bread needs no preparation.
4. Take the plate and bring it to the delivery.

The faster the delivery, the bigger the bonus. A customer who leaves without eating costs points.

| Action | Keys |
| --- | --- |
| Move | Arrows, or WASD (ZQSD on an AZERTY keyboard) |
| Use what is in front of you | Space or E |
| Start / play again | Enter |
| Pause | P |
| Quit | Esc |

## How to compile ?

You need CMake 3.16 or newer and a C++17 compiler.

```bash
cmake -B build
cmake --build build
./build/Restaurant
```

The game uses [raylib](https://www.raylib.com) 5.5. CMake looks for it in this order:

1. the folder given with `-DRAYLIB_SOURCES=<folder>`, which must contain `raylib.h` and the compiled library (`C:/raylib/raylib/src` is found automatically on Windows);
2. a version installed on the system;
3. otherwise it is downloaded and compiled with the game. On Debian / Ubuntu this needs:

```bash
sudo apt install cmake g++ git libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libwayland-dev libxkbcommon-dev
```

## Tests

The rules of the game are tested without any window:

```bash
ctest --test-dir build --output-on-failure
```

Add `-DGUSFOOD_BUILD_GAME=OFF` to the first `cmake` command to build only the tests, without raylib.

## Technical details

The game is coded with C++ 17 using Raylib for the graphical interface.

- The MVC (Model View Controller) pattern is used to unlink the model from the view and other future observers.
- The model sends typed events (`src/game_events.hpp`) to its observers. The view only knows what these events tell.
- The view sends keys to the controller, which turns them into actions on the model (`src/key_binding.cpp`).
- All the values that balance the game are in `src/game_rules.hpp`, and the recipes are in `src/food.cpp`.
- All parameters and attributes have custom types in order to facilitate maintainability.

## To improve

- Sounds and music
- Keep the best score between two launches
- A screen to change the keys (`Controller::rebindKey` already exists)
- More kitchens and recipes
