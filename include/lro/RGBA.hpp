#ifndef LORE_RGBA_H
#define LORE_RGBA_H

// std
#include <cstdint> // std::uint32_t, std::uint8_t
#include <cstddef> // std::size_t

namespace owl { namespace gfx { struct BGRA; }; };

namespace lore {
  struct RGBA{
    std::uint8_t r{};
    std::uint8_t g{};
    std::uint8_t b{};
    std::uint8_t a{ 255 };

    RGBA() = default;
    RGBA(std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha)
      : r{ red }, g{ green }, b{ blue }, a{ alpha } {}
    RGBA(std::uint32_t hex, std::uint8_t alpha)
      : r{ static_cast<std::uint8_t>((hex >> 16) & 0xFFu) },
        g{ static_cast<std::uint8_t>((hex >>  8) & 0xFFu) },
        b{ static_cast<std::uint8_t>(hex & 0xFFu) },
        a{ alpha } {}
    RGBA(std::uint32_t hex) : RGBA{ hex, 255 } {}

    [[ nodiscard ]] constexpr static std::size_t Size() noexcept { return sizeof(RGBA); }

    explicit operator owl::gfx::BGRA() const;
  };

  static_assert(sizeof(RGBA) == 4, "RGBA pixel ");
};

#endif // !LORE_RGBA_H
