#ifndef LORE_SHAPE_H
#define LORE_SHAPE_H

#include <cstdint> // std::int32_t

namespace lore {
  namespace shape {
    struct Point{
      std::int32_t x{};
      std::int32_t y{};

      Point operator+(const Point& other) {
        return Point{ other.x + x, other.y + y };
      }
    };

    struct Line {
      Point a{};
      Point b{};
    };

    struct Triangle {
      Point a{};
      Point b{};
      Point c{};
    };

    struct Rectangle {
      Point  position; // top-left
      std::int32_t width;
      std::int32_t height;
    };

    struct Circle {
      Point        center;
      std::int32_t radius;
    };
  };
};

#endif // !LORE_SHAPE_H
