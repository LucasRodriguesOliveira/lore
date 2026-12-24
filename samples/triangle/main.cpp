#include "lro/Colors.hpp"
#include <iostream>

// lore
#include <lore.hpp>

using namespace lore;

constexpr unsigned int Width{ 256 };
constexpr unsigned int Height{ 144 };

class Hello : public GameEngine {
private:
  Triangle triangle{ Point{ 125, 50 }, Point{ 100, 75 }, Point{ 150, 75 } };
  RGBA fillColor   = LORE_COLOR_SCARLET_RUSH;
  RGBA borderColor = LORE_COLOR_YELLOW;

public:
  Hello() : GameEngine{ {
    .title     = "Hello, Lore!",
    .width     = Width,
    .height    = Height,
    .pixelSize = 4
  } } {}

  void OnCreate() override {
    std::cout << "Hello, Lore!\n";
    std::cout << "Triangle sample\n";
  }

  void OnUpdate(double) override {
    Clear();
    Fill(triangle, fillColor);
    Draw(triangle, borderColor);
  }
};

int main(int argc, char** argv) { return Start<Hello>(argc, argv); }
