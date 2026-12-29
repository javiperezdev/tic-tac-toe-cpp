# Tic-Tac-Toe in C++

## Description

A Tic-Tac-Toe game written in C++ with raylib.

## Goal

Built to learn C++.

## Preview

![Player wins](docs/assets/PlayerWon.png)

![AI wins](docs/assets/AiWon.png)

![Draw](docs/assets/Draw.png)

## How to run

Requires `g++` with C++17 and raylib installed.

```bash
git clone https://github.com/javiperezdev/tic-tac-toe-cpp.git
cd tic-tac-toe-cpp
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o build/tic-tac-toe -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./build/tic-tac-toe
```
