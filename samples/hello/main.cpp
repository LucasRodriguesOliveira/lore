// lore
#include <lore.hpp>

class Hello : public lore::GameEngine {
public:
  Hello() : GameEngine{ lore::Config{
    .title     = "Hello, lore!",
    .width     = 256,
    .height    = 144,
    .pixelSize = 4
  } } {}

  void OnUpdate(double) override {}
};

int main(int argc, const char** argv) { return lore::Start<Hello>(argc, argv); }
