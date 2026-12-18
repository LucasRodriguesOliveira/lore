#include <cassert>

#include <lro/gfx/BGRA.hpp>
#include "lro/RGBA.hpp"

namespace lore {
  RGBA::operator owl::gfx::BGRA() const {
    static_assert(Size() == owl::gfx::BGRA::size(), "RGBA and BGRA should have the same size");

    return owl::gfx::BGRA{ b, g, r, a };
  }
};
