#include "lro/Colors.hpp"
#include "lro/Shapes.hpp"
#include <vector>
#include <iostream>

// lore
#include <lore.hpp>

using namespace lore;

constexpr unsigned int Width{ 256 };
constexpr unsigned int Height{ 144 };

// Try changing some values bellow.
// At the bottom of the class there are a few helper functions, dont't worry. Focus on what happens inside OnUpdate

class Hello : public GameEngine {
private:
  void drawSmileyFace() {
    Draw(face, LORE_COLOR_WHITE);
    Draw(leftEye, LORE_COLOR_WHITE);
    Draw(rightEye, LORE_COLOR_WHITE);
    Draw(upperLip, LORE_COLOR_WHITE);
    for (const Point& p : lipShape) {
      Draw(p, LORE_COLOR_WHITE);
    }
    Draw(lowerLip, LORE_COLOR_WHITE);
  }

public:
  Hello() : GameEngine{ {
    .title     = "Hello, Lore!",
    .width     = Width,
    .height    = Height,
    .pixelSize = 4
  } } {}

  void OnCreate() override {
    std::cout << "Hello, Lore!\n";
    std::cout << "Have fun with Lore\n";
  }

  void OnUpdate(double) override {
    Clear(0x333333);
    drawSmileyFace();
    drawHello(Point{ 16, 20 }, 4, 4, LORE_COLOR_GREY_OLIVE);
    drawLore(Point{ Width - 60, Height - 20 }, 4, 4, LORE_COLOR_SCARLET_RUSH);
  }

private:
  const Point faceCenter{ Width / 2, Height / 2 };
  const Circle face{ faceCenter, 40 };
  const Circle leftEye{ Point{ faceCenter.x - 16, faceCenter.y }, 8 };
  const Circle rightEye{ Point{ faceCenter.x + 16, faceCenter.y }, 8 };
  const Line upperLip{
    Point{ leftEye.center.x, face.center.y + 16 },
    Point{ rightEye.center.x, face.center.y + 16 }
  };
  const Line lowerLip{
    Point{ upperLip.a.x + 9, upperLip.a.y + 9 },
    Point{ upperLip.b.x - 9, upperLip.b.y + 9 }
  };

  const std::vector<Point> lipShape{
    { upperLip.a.x, upperLip.a.y + 1 },
    { upperLip.a.x, upperLip.a.y + 2 },
    { upperLip.a.x + 1, upperLip.a.y + 2 },
    { upperLip.b.x, upperLip.b.y + 1 },
    { upperLip.b.x, upperLip.b.y + 2 },
    { upperLip.b.x - 1, upperLip.b.y + 2 },
    { upperLip.a.x + 1, upperLip.a.y + 3 },
    { upperLip.a.x + 2, upperLip.a.y + 4 },
    { upperLip.a.x + 3, upperLip.a.y + 4 },
    { upperLip.b.x - 1, upperLip.b.y + 3 },
    { upperLip.b.x - 2, upperLip.b.y + 4 },
    { upperLip.b.x - 3, upperLip.b.y + 4 },
    { upperLip.a.x + 3, upperLip.a.y + 5 },
    { upperLip.a.x + 4, upperLip.a.y + 6 },
    { upperLip.a.x + 5, upperLip.a.y + 6 },
    { upperLip.b.x - 3, upperLip.b.y + 5 },
    { upperLip.b.x - 4, upperLip.b.y + 6 },
    { upperLip.b.x - 5, upperLip.b.y + 6 },
    { upperLip.a.x + 6, upperLip.a.y + 7 },
    { upperLip.a.x + 7, upperLip.a.y + 8 },
    { upperLip.a.x + 8, upperLip.a.y + 8 },
    { upperLip.b.x - 6, upperLip.b.y + 7 },
    { upperLip.b.x - 7, upperLip.b.y + 8 },
    { upperLip.b.x - 8, upperLip.b.y + 8 },
  };

  void drawHello(Point pos, int size, int gap, RGBA color) {
    const static std::vector<Line> letterH{ letter_H(Point{ pos.x + size, pos.y }, size) };
    const static std::vector<Line> letterE{ letter_E(Point{ pos.x + 3 * size + gap, pos.y }, size) };
    const static std::vector<Line> letterL1{ letter_L(Point{ pos.x + 5 * size + 2 * gap, pos.y }, size) };
    const static std::vector<Line> letterL2{ letter_L(Point{ pos.x + 7 * size + 3 * gap, pos.y }, size) };
    const static Circle letterO{ Point{ pos.x + 9 * size + 4 * gap, pos.y }, size };

    drawStrokes(letterH, color);
    drawStrokes(letterE, color);
    drawStrokes(letterL1, color);
    drawStrokes(letterL2, color);
    Draw(letterO, color);
  }

  void drawLore(Point pos, int size, int gap, RGBA color) {
    const static std::vector<Line> letterL{ letter_L(Point{ pos.x + size, pos.y }, size) };
    const static Circle letterO1{ Point{ pos.x + 3 * size + gap, pos.y }, size };
    const static Circle letterO2{ Point{ pos.x + 5 * size + 2 * gap, pos.y - size / 2 }, size - 1 };
    const static std::vector<Line> letterR{ letter_R(Point{ pos.x + 1 + 5 * size + 2 * gap, pos.y + 1 }, size) };
    const static std::vector<Line> letterE{ letter_E(Point{ pos.x + 7 * size + 3 * gap, pos.y }, size) };

    drawStrokes(letterL, color);
    Draw(letterO1, color);
    Draw(letterO2, color);
    drawStrokes(letterR, color);
    drawStrokes(letterE, color);
  }

  void drawStrokes(const std::vector<Line>& strokes, RGBA color) {
    for (const Line& stroke : strokes) {
      Draw(stroke, color);
    }
  }

  std::vector<Line> letter_H(Point pos, int size) {
    return std::vector<Line>{
      Line{ { pos.x - size, pos.y - size }, { pos.x - size, pos.y + size } },
      Line{ { pos.x + size, pos.y - size }, { pos.x + size, pos.y + size } },
      Line{ { pos.x - size, pos.y }, { pos.x + size, pos.y } }
    };
  }

  std::vector<Line> letter_E(Point pos, int size) {
    return std::vector<Line>{
      Line{ { pos.x - size, pos.y - size }, { pos.x - size, pos.y + size } },
      Line{ { pos.x - size, pos.y - size }, { pos.x + size, pos.y - size } },
      Line{ { pos.x - size, pos.y }, { pos.x + size, pos.y } },
      Line{ { pos.x - size, pos.y + size }, { pos.x + size, pos.y + size } },
    };
  }

  std::vector<Line> letter_L(Point pos, int size) {
    return std::vector<Line>{
      Line{ { pos.x - size, pos.y - size }, { pos.x - size, pos.y + size } },
      Line{ { pos.x - size, pos.y + size }, { pos.x + size, pos.y + size } }
    };
  }

  std::vector<Line> letter_R(Point pos, int size) {
    return std::vector<Line>{
      Line{ { pos.x - size, pos.y }, { pos.x - size, pos.y + size } },
      Line{ { pos.x - size + 1, pos.y }, { pos.x + size, pos.y + size } },
    };
  }
};

int main(int argc, char** argv) { return Start<Hello>(argc, argv); }
