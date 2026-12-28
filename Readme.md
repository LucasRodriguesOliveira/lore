# LORE

Lightweight Oliveira Rendering Engine. A small 2D engine on top of [owl](https://github.com/LucasRodriguesOliveira/owl), inspired by [Javidx9's olc::ConsoleGameEngine.](https://github.com/OneLoneCoder/Javidx9/tree/master/ConsoleGameEngine)

![Hello Lore Sample](https://github.com/LucasRodriguesOliveira/lore/blob/master/resources/Hello%20Lore%20sample.gif)

![Input Sample](https://github.com/LucasRodriguesOliveira/lore/blob/master/resources/Input.gif)

## What lore is?

- A pixel engine: a low-resolution canvas of RGB pixels, scaled up to the window
- You write a class, override three functions, and draw with simple calls. That's it!
- Everything beyond the basics (sprites, text, audio, debug tools) is opt-in with bit flags (Adding or removing features shouldn't be a problem)

## And what it is not?

- A scene graph
- An ECS
- A physics engine
- A 3D renderer

## Known Limitations

### Integer Scaling

LORE uses integer scaling to preserve the original pixel dimensions and avoid interpolation artifacts

When the window dimensions are smaller than the internal canvas, the image may be cropped rather than downscaled. This is an intentional limitation of the current rendering implementation

## Requirements

- Linux with a Wayland session (`echo $XDG_SESSION_TYPE` should print `wayland`)
- GCC 13+ or Clang 17+ (`C++20`), CMake 3.20+
- The same libwayland minimum as owl (see owl's Readme)


**On Fedora:**

```
sudo dnf install gcc-c++ cmake ninja-build wayland-devel wayland-protocols-devel
sudo dnf install freetype-devel        # only for text (LORE_WITH_TEXT)
```

## Get the code

don't forget owl git submodule, so clone with it:

```
git clone --recurse-submodules https://github.com/LucasRodriguesOliveira/lore
```

buuuut... if you cloned without it: `git submodule update --init --recursive`.

## Build

```bash
cmake -S . -B build -G Ninja -DLORE_BUILD_SAMPLES=ON
cmake --build build
./build/bin/Hello
```

| Option | Default | Meaning |
|---|---|---|
| `LORE_BUILD_SAMPLES` | `OFF` | Build the programs in `samples/` |
| `LORE_WITH_TEXT` | `OFF` | Build with text support (FreeType) |
| `LORE_WITH_AUDIO` | `OFF` | Build with audio support (miniaudio) |
| `LORE_SANITIZE` | `OFF` | AddressSanitizer + UBSan (`sudo dnf install libasan libubsan`) |
| `CMAKE_BUILD_TYPE` | `Debug` | `Release` removes the debug overlay and its cost |

## Using lore from another CMake project

It is easy as expected

```cmake
add_subdirectory(path/to/lore lore)
target_link_libraries(my_game PRIVATE lore::lore)
```
 
```cpp
#include <lro/lore.hpp>

// :D
```

lore builds owl for you and links it

Your own code does not need to include owl (yay!)

## What a game looks like (WIP)

```cpp
#include <lro/lore.hpp>

class Demo : public GameEngine {
private:
  Sprite m_hero;
  Font   m_font;
  Sound  m_jump;

public:
  Demo() : GameEngine{ {
    .title = "demo",
    .width = 256,
    .height = 144,
    .pixelSize = 4,
    .features = LORE_TEXT | LORE_AUDIO
  } },
    m_hero{ "assets/hero.png" },
    m_font{ *this, "assets/pixel.ttf", 12 },
    m_jump{ *this, "assets/jump.wav" } {}

  void OnCreate() override {
    Debug.Show(LORE_DEBUG_FPS | LORE_DEBUG_MEM);
  }

  void OnUpdate(double dt) override {
    if (GetKey(KEY_ESC).pressed)   Quit();
    if (GetKey(KEY_F3).pressed)    GetDebug().Toggle();
    if (GetKey(KEY_SPACE).pressed) m_jump.Play();

    Clear(LORE_COLOR_DARK_BLUE);
    Draw(m_hero, Point{ 40, 60 });
    Fill(Circle{ { 128, 72 }, 8 }, LORE_COLOR_RED);
    Draw("hello", Point{ 4, 4 }, LORE_COLOR_WHITE, m_font);
  }
};

int main(int argc, char** argv) { return Start<Hello>(argc, argv); }
```

## Documentation

Brace yourself, it is HUGE!!!!

### Hooks

All available directly from `GameEngine` class

- `OnCreate()`; As expected runs before everything else
- `OnUpdate(dt)`; Runs on every frame call
- `OnDestroy()`; Runs after everything and on exceptions throws (seems a glood place to add your cleanup routine)
- `Quit()` Forces the main loop to end and proceed of expected cleanup (Quit button calls Quit function, how original...)

### Shapes

Lore works mostly with basic shapes, so don't expect to have a built-in dodecahedron

```cpp
namespace shape {
  struct Point{
    std::int32_t x{};
    std::int32_t y{};
  };

  struct Line {
    Point a{};
    Point b{};
  };

  struct Triangle {
    Point a{};
    Point b{};
    Point c{};
  };

  struct Rectangle {
    Point  position; // top-left
    double width;
    double height;
  };

  struct Circle {
    Point  center;
    double radius;
  };
};
```

### Features

| Feature | How to turn on | Library |
|---|---|---|
| Sprites | always available | stb_image |
| Text | `.features = lore::LORE_TEXT` (or `Enable(...)`), and build with `LORE_WITH_TEXT` | FreeType |
| Audio | `.features = lore::LORE_AUDIO` (or `Enable(...)`), and build with `LORE_WITH_AUDIO` | miniaudio |

Using a feature that is off throws `std::logic_error`

### Debug overlay

Access can be achieved via abstract `Debug` object present as a member of GameEngine class:

```cpp
Debug.Show(lore::LORE_DEBUG_FPS | lore::LORE_DEBUG_AVG_FRAME_TIME | lore::LORE_DEBUG_MEM | lore::LORE_DEBUG_CPU);
Debug.Log("enemy spawned");
Debug.Value("player.x", m_playerX);
Debug.Toggle();
```

Doesn't build in release, so don't worry (probably will just break, but you don't mind right?)

## Project layout
 
```
CMakeLists.txt     project settings, options, dependencies
include/lro/       public headers (#include <lro/lore.hpp>)
src/               library sources and private headers
vendors/           owl (submodule) and single-header libraries (stb, miniaudio)
samples/           example programs
docs/              design notes
```

## License
 
MIT. See [LICENSE](LICENSE).
 
## Credits
 
Inspired by Javidx9's videos and `olc::ConsoleGameEngine` (OneLoneCoder). lore contains none of his code.
