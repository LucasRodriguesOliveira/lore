
// lore
#include "lro/Canvas.hpp"
#include "lro/Shapes.hpp"
#include <cstdint>
#include <cstdlib>

namespace lore {
  using shape::Point;
  using shape::Line;

  void Canvas::Draw(Point p, RGBA color) {
    if (p.x < 0 || p.y < 0 ||
        static_cast<std::uint32_t>(p.x) >= width ||
        static_cast<std::uint32_t>(p.y) >= height) {
      return;
    }

    const std::size_t index{
      static_cast<std::size_t>(p.y) * width +
      static_cast<std::size_t>(p.x)
    };
    pixels[index] = color;
  }

  void Canvas::plotHigh(Point a, Point b, RGBA color) {
    int dx{ b.x - a.x };
    int dy{ b.y - a.y };
    int xi{ 1 };

    if (dx < 0) {
      xi = -1;
      dx = -dx;
    }

    int D{ (2 * dx) - dy };
    int x{ a.x };

    for (int y{ a.y }; y <= b.y; y++) {
      Draw(Point{ x, y }, color);

      if (D > 0) {
        x += xi;
        D += 2 * (dx - dy);
      } else {
        D += 2 * dx;
      }
    }
  }

  void Canvas::plotLow(Point a, Point b, RGBA color) {
    int dx{ b.x - a.x };
    int dy{ b.y - a.y };
    int yi{ 1 };

    if (dy < 0) {
      yi = -1;
      dy = -dy;
    }

    int D{ (2 * dy) - dx };
    int y{ a.y };

    for (int x{ a.x }; x <= b.x; x++) {
      Draw(Point{ x, y }, color);

      if (D > 0) {
        y += yi;
        D += 2 * (dy - dx);
      } else {
        D += 2 * dy;
      }
    }
  }

  /**
   * @about Bresenham's line algorithm
   * @see https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm
   */
  void Canvas::Draw(Line line, RGBA color) {
    const Point& pA{ line.a };
    const Point& pB{ line.b };

    if (abs(pB.y - pA.y) < abs(pB.x - pA.x)) {
      if (pA.x > pB.x) {
        plotLow(pB, pA, color);
      } else {
        plotLow(pA, pB, color);
      }
    } else {
      if (pA.y > pB.y) {
        plotHigh(pB, pA, color);
      } else {
        plotHigh(pA, pB, color);
      }
    }
  }
}
