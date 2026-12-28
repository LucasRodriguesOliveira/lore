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
    double x{};
    double y{};

    Rectangle   shape{};
    lore::Color fillColor{};
    lore::Color borderColor{};

    Player(int x, int y, int w, int h, lore::Color fill, lore::Color border)
      : x{ static_cast<double>(x) }, y{ static_cast<double>(y) },
        shape{ Point{ x - ( w / 2 ), y - ( h / 2 ) }, w, h },
        fillColor{ fill }, borderColor{ border } {}

    void Move(double dx, double dy) {
      x += dx;
      y += dy;

      shape.position.x = static_cast<int>(x);
      shape.position.y = static_cast<int>(y);
    }
  } player{ Width / 2, Height / 2, 25, 25, LORE_COLOR_WHITE, LORE_COLOR_WHITE };

  const int SPEED{ 100 };
  std::size_t fillColorCount{};
  std::size_t borderColorCount{};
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
    double x{};
    double y{};

    if (GetKey(KEY_UP).held)    y -= SPEED * deltaTime;
    if (GetKey(KEY_DOWN).held)  y += SPEED * deltaTime;
    if (GetKey(KEY_RIGHT).held) x += SPEED * deltaTime;
    if (GetKey(KEY_LEFT).held)  x -= SPEED * deltaTime;

    player.Move(x, y);

    if (GetKey(KEY_SPACE).pressed) {
      player.fillColor = colors[fillColorCount++];

      if (fillColorCount >= colors.size()) {
        fillColorCount = 0;
      }
    }

    if (GetMouse(BTN_LEFT).pressed) {
      player.borderColor = colors[borderColorCount++];

      if (borderColorCount >= colors.size()) {
        borderColorCount = 0;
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

    std::cout << "\nInstructions:\n"
      << "\tArrow keys: Move the player\n"
      << "\tSpacebar: Change fill color\n"
      << "\tMouse Left button: Change border color\n"
      << "\tEsc: Close window\n";
  }

  void OnUpdate(double deltaTime) override {
    Clear();
    handleInput(deltaTime);
    Fill(player.shape, player.fillColor);
    Draw(player.shape, player.borderColor);
  }
};

int main(int argc, char** argv) { return Start<Demo>(argc, argv); }
