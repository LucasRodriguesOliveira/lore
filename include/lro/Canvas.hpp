#ifndef LORE_CANVAS_H
#define LORE_CANVAS_H

// std
#include <cstdint>   // std::uint32_t
#include <cstddef>   // std::size_t
#include <vector>    // std::vector<T>
#include <algorithm> // std::fill
#include <iterator>  // std::begin, std::end
#include <span>      // std::span

// lore
#include "RGBA.hpp"
#include "Shapes.hpp"
#include "Colors.hpp"

namespace lore {
  class Canvas {
  private:
    std::uint32_t width;
    std::uint32_t height;
    std::vector<RGBA> pixels;

    void plotHigh(shape::Point a, shape::Point b, RGBA color);
    void plotLow(shape::Point a, shape::Point b, RGBA color);
    void jeskoCircle(shape::Circle c, RGBA color);

  public:
    Canvas(std::uint32_t width, std::uint32_t height)
      : width{ width }, height{ height }, pixels( static_cast<std::size_t>(width) * height ) {}

    void Draw(shape::Point p, RGBA color);
    void Draw(shape::Line l, RGBA color);
    void Draw(shape::Triangle t, RGBA color);
    void Draw(shape::Rectangle r, RGBA color);
    void Draw(shape::Circle c, RGBA color);

    void Fill(shape::Triangle t, RGBA color);
    void Fill(shape::Rectangle r, RGBA color);
    void Fill(shape::Circle c, RGBA color);

    void Clear(RGBA color = RGBA{ LORE_COLOR_BLACK }) {
      std::fill(std::begin(pixels), std::end(pixels), color);
    }

    [[ nodiscard ]] std::uint32_t Width() const noexcept { return width; }
    [[ nodiscard ]] std::uint32_t Height() const noexcept { return height; }
    [[ nodiscard ]] std::span<const RGBA> Pixels() const noexcept { return pixels; }
  };
};

#endif // !LORE_CANVAS_H
