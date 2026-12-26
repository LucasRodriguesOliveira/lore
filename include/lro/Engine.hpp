#ifndef LORE_ENGINE_H
#define LORE_ENGINE_H

// std
#include <cstdint>
#include <stdexcept> // std::invalid_argument

// lore
#include "Config.hpp"
#include "Canvas.hpp"
#include "RGBA.hpp"
#include "Shapes.hpp"
#include "lro/Colors.hpp"

namespace lore {
  namespace engine {
    class GameEngine {
    private:
      Config config;
      Canvas canvas;
      bool quit{ false };

    static Config validateConfig(Config c) {
      if (c.width == 0) {
        throw std::invalid_argument{ "Invalid screen width value. Cannot be 0 (Zero)." };
      } else if (c.height == 0) {
        throw std::invalid_argument{ "Invalid screen height value. Cannot be 0 (Zero)." };
      } else if (c.pixelSize == 0) {
        throw std::invalid_argument{ "Invalid screen pixel size value. Cannot be 0 (Zero)." };
      }

      return c;
    }

    protected:
      explicit GameEngine(Config config)
        : config{ validateConfig(config) },
          canvas{ config.width, config.height } {}

      virtual ~GameEngine() = default;

      GameEngine(const GameEngine&) = delete;
      GameEngine& operator=(const GameEngine&) = delete;

      virtual void OnUpdate(double deltaTime) = 0;
      virtual void OnCreate() {}
      virtual void OnDestroy() {}

      void Clear(RGBA color = LORE_COLOR_BLACK) { canvas.Clear(color); }
      void Draw(shape::Point p, RGBA c)     { canvas.Draw(p, c); }
      void Draw(shape::Line l, RGBA c)      { canvas.Draw(l, c); }
      void Draw(shape::Triangle t, RGBA c)  { canvas.Draw(t, c); }
      void Draw(shape::Rectangle r, RGBA c) { canvas.Draw(r, c); }
      void Draw(shape::Circle ci, RGBA co)  { canvas.Draw(ci, co); }
      void Fill(shape::Triangle t, RGBA c)  { canvas.Fill(t, c); }
      void Fill(shape::Rectangle r, RGBA c) { canvas.Fill(r, c); }
      void Fill(shape::Circle ci, RGBA co)  { canvas.Fill(ci, co); }

      std::uint32_t ScreenWidth() const noexcept { return canvas.Width(); }
      std::uint32_t ScreenHeight() const noexcept { return canvas.Height(); }

    public:
      void Run();
      void Quit() noexcept { quit = true; }
    };
  };
};

#endif // !LORE_ENGINE_H
