// std
#include <cstdint>
#include <cstdlib>

// lore
#include "lro/Canvas.hpp"
#include "lro/Shapes.hpp"

namespace lore {
  using shape::Point;
  using shape::Line;
  using shape::Triangle;
  using shape::Rectangle;
  using shape::Circle;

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

    if (std::abs(pB.y - pA.y) < std::abs(pB.x - pA.x)) {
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

  void Canvas::Draw(Triangle triangle, RGBA color) {
    const Line lineA{ triangle.a, triangle.b };
    const Line lineB{ triangle.b, triangle.c };
    const Line lineC{ triangle.c, triangle.a };

    Draw(lineA, color);
    Draw(lineB, color);
    Draw(lineC, color);
  }

  void Canvas::Draw(Rectangle rectangle, RGBA color) {
    const Point pTopLeft{ rectangle.position };
    const Point pTopRight{ Point{ .x = rectangle.width } + rectangle.position };
    const Point pBottomLeft{ pTopLeft.x, pTopLeft.y + rectangle.height };
    const Point pBottomRight{ pTopRight.x, pBottomLeft.y };

    const Line lNorth{ pTopLeft, pTopRight };
    const Line lWest{ pTopLeft, pBottomLeft };
    const Line lEast{ pTopRight, pBottomRight };
    const Line lSouth{ pBottomLeft, pBottomRight };

    Canvas::Draw(lNorth, color);
    Canvas::Draw(lWest, color);
    Canvas::Draw(lSouth, color);
    Canvas::Draw(lEast, color);
  }

  void Canvas::jeskoCircle(Circle circle, RGBA color) {
    const Point center{ circle.center };
    if (circle.radius < 0) {
      return;
    }

    int t1{ circle.radius >> 4 };
    int x{ circle.radius };
    int y{};

    while( x >= y ) {
      Canvas::Draw(Point{ center.x + x, center.y + y }, color);
      Canvas::Draw(Point{ center.x - x, center.y + y }, color);
      Canvas::Draw(Point{ center.x + x, center.y - y }, color);
      Canvas::Draw(Point{ center.x - x, center.y - y }, color);
      Canvas::Draw(Point{ center.x + y, center.y + x }, color);
      Canvas::Draw(Point{ center.x - y, center.y + x }, color);
      Canvas::Draw(Point{ center.x + y, center.y - x }, color);
      Canvas::Draw(Point{ center.x - y, center.y - x }, color);

      t1 += ++y;
      int t2{ t1 - x };

      if (t2 >= 0) {
        t1 = t2;
        x++;
      }
    }
  }

  void Canvas::Draw(Circle circle, RGBA color) {
    jeskoCircle(circle, color);
  }
}
