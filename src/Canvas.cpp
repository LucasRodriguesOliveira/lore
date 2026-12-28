// std
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <algorithm>

// lore
#include "lro/Canvas.hpp"
#include "lro/RGBA.hpp"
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
    const Point pTopRight{ Point{ .x = rectangle.width - 1 } + rectangle.position };
    const Point pBottomLeft{ pTopLeft.x, pTopLeft.y + rectangle.height - 1 };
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

  /**
   * @about Jesko's Midpoint circle algorithm
   * @see https://en.wikipedia.org/wiki/Midpoint_circle_algorithm
   */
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
        x--;
      }
    }
  }

  void Canvas::Draw(Circle circle, RGBA color) {
    jeskoCircle(circle, color);
  }

  double length(Point a, Point b) {
    return std::sqrt(std::pow(b.x - a.x, 2) + std::pow(b.y - a.y, 2));
  }

  Point midpoint(Point a, Point b) {
    return Point{
      (a.x + b.x) / 2,
      (a.y + b.y) / 2
    };
  }

  // Shoelace method
  double triangleArea(Triangle t) {
    const Point& a{ t.a };
    const Point& b{ t.b };
    const Point& c{ t.c };

    return std::abs(
        a.x * (b.y - c.y)
      + b.x * (c.y - a.y)
      + c.x * (a.y - b.y)
    ) / 2.0;
  }

  // Pineda's edge function
  int edgeFunction(const Point& a, const Point& b, const Point& c) {
    return (c.x - a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x);
  }

  void Canvas::Fill(Triangle triangle, RGBA color) {
    const int minX{ std::min(std::min(triangle.a.x, triangle.b.x), triangle.c.x) };
    const int maxX{ std::max(std::max(triangle.a.x, triangle.b.x), triangle.c.x) };
    const int minY{ std::min(std::min(triangle.a.y, triangle.b.y), triangle.c.y) };
    const int maxY{ std::max(std::max(triangle.a.y, triangle.b.y), triangle.c.y) };

    // const int boundWidth{ static_cast<int>(length(Point{ minX, minY }, Point{ maxX, minY })) };
    // const int boundHeight{ static_cast<int>(length(Point{ minX, minY }, Point{ minX, maxY })) };

    for (int x{ minX }; x <= maxX; x++) {
      for (int y{ minY }; y <= maxY; y++) {
        bool inside{ true };
        const Point p{ x, y };

        inside &= (edgeFunction(triangle.a, triangle.b, p) >= 0);
        inside &= (edgeFunction(triangle.b, triangle.c, p) >= 0);
        inside &= (edgeFunction(triangle.c, triangle.a, p) >= 0);

        if (inside) {
          Draw(p, color);
        }
      }
    }
  }

  void Canvas::Fill(Rectangle rect, RGBA color) {
    const Point pTopLeft{ rect.position };
    const Point pTopRight{ Point{ .x = rect.width - 1 } + rect.position };
    const Point pBottomLeft{ pTopLeft.x, pTopLeft.y + rect.height - 1 };
    const Point pBottomRight{ pTopRight.x, pBottomLeft.y };

    Triangle t1{ pTopLeft, pBottomLeft, pBottomRight };
    Triangle t2{ pTopLeft, pBottomRight, pTopRight };

    Canvas::Fill(t1, color);
    Canvas::Fill(t2, color);
  }

  void Canvas::Fill(Circle circle, RGBA color) {
    const int& radius{ circle.radius };
    const int  radiusSquared{ radius * radius };

    for (int y{ -radius }; y <= radius; y++) {
      const int x{ static_cast<int>(std::sqrt(radiusSquared - y*y)) };

      for (int dx{ -x }; dx <= x; dx++) {
        Draw(Point{ circle.center.x + dx, circle.center.y + y }, color);
      }
    }
  }
}
