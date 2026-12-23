#ifndef LORE_SHAPE_H
#define LORE_SHAPE_H

#include <cstdint> // std::int32_t

namespace lore {
  namespace shape {
    struct Point{
      std::int32_t x{};
      std::int32_t y{};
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
      double width;
      double height;
    };

    struct Circle {
      Point  center;
      double radius;
    };
  };
};

#endif // !LORE_SHAPE_H
