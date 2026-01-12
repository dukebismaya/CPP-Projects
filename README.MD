# Bouncy Ball Simulation

![PREVIEW](image.png)

A physics-based bouncing ball simulation built with SDL3 and C++.


## Installation

### Windows (MinGW)

1. Ensure SDL3 headers are in `src/include/SDL3/`
2. Ensure SDL3 libraries are in `src/lib/`
3. Copy `SDL3.dll` from `src/bin/` to the project root

### Linux

Install SDL3 development package:
```bash
# Ubuntu/Debian
sudo apt-get install libsdl3-dev

# Fedora
sudo dnf install SDL3-devel

# Arch Linux
sudo pacman -S sdl3
```

## Compilation

### Windows (Command Prompt or PowerShell)

```cmd
g++ main_app.cpp -o main_app.exe -I src/include -L src/lib -lmingw32 -lSDL3
```

### Linux

```bash
g++ main_app.cpp -o main_app $(sdl3-config --cflags --libs)
```

Or manually:
```bash
g++ main_app.cpp -o main_app -I/usr/include/SDL3 -lSDL3
```

## Running

### Windows
```cmd
main_app.exe
```

### Linux
```bash
./main_app
```

## Controls

- **Space**: Exit the application
- **Close window**: Exit the application
