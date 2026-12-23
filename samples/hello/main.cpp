// lore
#include <lore.hpp>

using namespace lore;

class Hello : public GameEngine {
private:
  Line line{ Point{}, Point{ 256, 144 } };

public:
  Hello() : GameEngine{ {
    .title     = "Hello, lore!",
    .width     = 256,
    .height    = 144,
    .pixelSize = 4
  } } {}

  void OnUpdate(double) override {
    Clear(LORE_COLOR_BLACK);
    Draw(line, LORE_COLOR_WHITE);
  }
};

int main(int argc, char** argv) { return Start<Hello>(argc, argv); }
