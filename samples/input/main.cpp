#include "lro/Colors.hpp"
#include <array>
#include <cstddef>
#include <iostream>

// lore
#include <linux/input-event-codes.h>
#include <lore.hpp>

using namespace lore;

constexpr unsigned int Width{ 256 };
constexpr unsigned int Height{ 144 };

class Demo : public GameEngine {
private:
  struct Player {
    Rectangle   shape{ Point{ (Width / 2) - 25, (Height / 2) - 25 }, 50, 50 };
    lore::Color fillColor{ LORE_COLOR_WHITE };
    lore::Color borderColor{ LORE_COLOR_GRAPHITE };

    void Move(int x, int y) {
      shape.position.x = x;
      shape.position.y = y;
    }
  } player{};

  const int SPEED{ 100 };
  std::size_t colorCount{};
  std::array<lore::Color, 10> colors{
    LORE_COLOR_WHITE,
    LORE_COLOR_SCARLET_RUSH,
    LORE_COLOR_BRIGHT_AMBER,
    LORE_COLOR_CELADON,
    LORE_COLOR_TRUE_COBALT,
    LORE_COLOR_TOMATO,
    LORE_COLOR_PLATINUM,
    LORE_COLOR_CHOCOLATE_PLUM,
    LORE_COLOR_DARK_COFFEE,
    LORE_COLOR_MOLTEN_LAVA,
  };

  void handleInput(double deltaTime) {
    int x{ player.shape.position.x };
    int y{ player.shape.position.y };

    if (GetKey(KEY_UP).held) {
      y -= static_cast<int>(SPEED * deltaTime);
    }

    if (GetKey(KEY_DOWN).held) {
      y += static_cast<int>(SPEED * deltaTime);
    }

    if (GetKey(KEY_RIGHT).held) {
      x += static_cast<int>(SPEED * deltaTime);
    }

    if (GetKey(KEY_LEFT).held) {
      x -= static_cast<int>(SPEED * deltaTime);
    }

    player.shape.position.x = x;
    player.shape.position.y = y;

    if (GetKey(KEY_SPACE).pressed) {
      player.fillColor = colors[colorCount++];

      if (colorCount >= colors.size()) {
        colorCount = 0;
      }
    }

    if (GetKey(KEY_ESC).pressed) {
      Quit();
    }
  }

public:
  Demo() : GameEngine{ {
    .title     = "Hello, Lore!",
    .width     = Width,
    .height    = Height,
    .pixelSize = 4
  } } {}

  void OnCreate() override {
    std::cout << "Hello, Lore!\n";
    std::cout << "Have fun with Lore\n";

    std::cout << "Use the arrow keys to move the player\n"
      << "And the spacebar to change colors\n";
  }

  void OnUpdate(double deltaTime) override {
    Clear();
    handleInput(deltaTime);
    Fill(player.shape, player.fillColor);
    Draw(player.shape, player.borderColor);
  }
};

int main(int argc, char** argv) { return Start<Demo>(argc, argv); }
