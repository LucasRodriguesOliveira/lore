// lore
#include "lro/Colors.hpp"
#include <lore.hpp>

using namespace lore;

class Hello : public GameEngine {
private:
  Triangle  triangle{ Point{ 100, 50 }, Point{ 150, 75 }, Point{ 125, 100 } };
  Rectangle rectangle{ Point{ 50, 50 }, 50, 50 };
  Circle    circle{ Point{ 75, 75 }, 10 };

public:
  Hello() : GameEngine{ {
    .title     = "Hello, lore!",
    .width     = 256,
    .height    = 144,
    .pixelSize = 4
  } } {}

  void OnUpdate(double) override {
    Clear(LORE_COLOR_BLACK);
    // Draw(rectangle, LORE_COLOR_WHITE);
    Draw(circle, LORE_COLOR_CHOCOLATE_PLUM);
  }
};

int main(int argc, char** argv) { return Start<Hello>(argc, argv); }
