#ifndef LORE_ENGINE_H
#define LORE_ENGINE_H

// std
#include <array>
#include <cstdint>
#include <stdexcept> // std::invalid_argument

// linux
#include <linux/input-event-codes.h>

// lore
#include "Config.hpp"
#include "Canvas.hpp"
#include "RGBA.hpp"
#include "Shapes.hpp"
#include "Colors.hpp"
#include "Input.hpp"

namespace lore {
  namespace engine {
    class GameEngine {
    private:
      Config config;
      Canvas canvas;

      bool quit{ false };

      std::array<input::KeyState, KEY_MAX + 1> keys{};
      std::array<input::KeyState, 5> mouse{};

      int mouseX{};
      int mouseY{};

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

      input::KeyState GetKey(std::size_t code) const noexcept {
        if (code >= keys.size()) {
          return input::KeyState{};
        }

        return keys[code];
      };

      input::KeyState GetMouse(std::size_t code) const noexcept {
        if ((code - BTN_LEFT) >= mouse.size()) {
          return input::KeyState{};
        }

        return mouse[code - BTN_LEFT];
      }

      int MouseX() const noexcept {
        return mouseX;
      }

      int MouseY() const noexcept {
        return mouseY;
      }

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
