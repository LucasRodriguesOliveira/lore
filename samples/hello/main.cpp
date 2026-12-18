// lore
#include "lro/Colors.hpp"
#include "lro/RGBA.hpp"
#include "lro/Shapes.hpp"
#include <lore.hpp>

using namespace lore;

class Hello : public GameEngine {
public:
  Hello() : GameEngine{ {
    .title     = "Hello, lore!",
    .width     = 256,
    .height    = 144,
    .pixelSize = 4
  } } {}

  void OnUpdate(double) override {
    Draw(Point{}, LORE_COLOR_WHITE);
    // Clear(LORE_COLOR_BLACK);
  }
};

int main(int argc, char** argv) { return Start<Hello>(argc, argv); }
