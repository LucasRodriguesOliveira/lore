#ifndef LORE_SHAPE_H
#define LORE_SHAPE_H

#include <cstdint> // std::int32_t

namespace lore {
  namespace shape {
    struct Point{
      std::int32_t x{};
      std::int32_t y{};
    };
  };
};

#endif // !LORE_SHAPE_H
