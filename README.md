# My Tiny Raylib Games

This repository contains some small games made with Raylib in C++.

## Some screenshots
### Game 1: "Go and Explore"
![Current status of the game "Go and Explore"](game-go-and-explore/screenshots/go-and-explore-3.png "Current 'Go and Explore' game screenshot")


## Raylib installation

### We'll need GCC (or alternative C99 compiler), make and git (to download raylib repo).
```bash
sudo apt install build-essential git
```

### Installing required dependencies
```bash
sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
```

### Clone raylib repo
```bash
git clone https://github.com/raysan5/raylib.git
```

### Build raylib using CMake
```bash
sudo apt install cmake
```

Building with cmake on Linux is easy, just use the following:

```bash
git clone https://github.com/raysan5/raylib.git raylib
cd raylib
mkdir build && cd build
cmake -DBUILD_SHARED_LIBS=ON ..
make
sudo make install
sudo ldconfig
```

### The simplest way to compile a Raylib program is by using the following command:

```bash
g++ game.cpp -std=c++17 -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o game
```