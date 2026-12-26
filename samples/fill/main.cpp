#include "lro/Colors.hpp"
#include "lro/Shapes.hpp"
#include <iostream>

// lore
#include <lore.hpp>

using namespace lore;

constexpr unsigned int Width{ 256 };
constexpr unsigned int Height{ 144 };

class Hello : public GameEngine {
private:
  // Triangle triangle1{
  //   Point{ (Width / 2), Height / 2 },
  //   Point{ (Width / 2), (Height / 2) - 20 },
  //   Point{ (Width / 2), (Height / 2) + 20 }
  // };
  Triangle triangle1{
    Point{ (Width / 2), (Height / 2) - 20 },
    Point{ (Width / 2) - 30, Height / 2 },
    Point{ (Width / 2), (Height / 2) + 20 }
  };
  Triangle triangle2{
    Point{ (Width / 2) + 30, Height / 2 },
    Point{ (Width / 2), (Height / 2) - 20 },
    Point{ (Width / 2), (Height / 2) + 20 }
  };
  Rectangle rectangle{ Point{ (Width / 2) - 50, (Height / 2) - 25 }, 100, 50 };
  Circle circle{ Point{ Width / 2, Height / 2 }, 12 };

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
    Fill(rectangle, LORE_COLOR_FOREST_GREEN);
    Draw(rectangle, LORE_COLOR_WHITE);
    Fill(triangle1, LORE_COLOR_BRIGHT_AMBER);
    Fill(triangle2, LORE_COLOR_BRIGHT_AMBER);
    Fill(circle, LORE_COLOR_TRUE_COBALT);
  }
};

int main(int argc, char** argv) { return Start<Hello>(argc, argv); }
