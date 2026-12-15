# DungeonX

A simple turn-based terminal rpg/dungeon gauntlet game I whipped up in 2 and a half weeks or so.

(note that this is barely working and there's definitely quite a few things that need fixing)

## Features

**Shop:** from there you can buy weapons and potions

**Combat:** very simple turn based combat. You can attack the monster you're facing 
(with your weapons or in the future your spells),
use a potion or move your inventory around, all of which cost a turn.

(that's it)

## Build Requirements

A C++ 23 capable compiler
<br>
CMake version 3.25 or later
<br>
Ninja (or whatever your preferred CMake generator is)

## Building and Running

### Standard build

```bash
cmake -B build -G Ninja
cmake --build build
```

### ASan build

```bash
cmake -B build-asan -G Ninja -DCMAKE_BUILD_TYPE=Debug -DENABLE_ASAN=ON
cmake --build build-asan
```

## Notes

This is my very first C++ project! As such, there's bound to be a bajillion issues but tbh, 
I'm happy with this.
<br>
Of course, there are still quite a few rough edges I'll have to iron out but whatevs, 
that's future me's problem.