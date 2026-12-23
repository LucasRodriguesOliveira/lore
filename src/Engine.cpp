// std
#include <algorithm> // std::clamp
#include <cstdint>
#include <span>

// owl
#include <lro/owl.hpp>

// lore
#include "lro/Engine.hpp"
#include "lro/RGBA.hpp"
#include "lro/Timer.hpp"

namespace lore {
  namespace engine {
    namespace {
      void drawPixel(owl::platform::Window& window,
                     std::uint8_t pixelSize,
                     RGBA pixelColor,
                     std::uint32_t pixelX,
                     std::uint32_t pixelY) {
        for (std::uint32_t py{}; py < pixelSize; py++) {
          for (std::uint32_t px{}; px < pixelSize; px++) {
            const std::uint32_t destinationX{ pixelX * pixelSize + px };
            const std::uint32_t destinationY{ pixelY * pixelSize + py };

            window.Draw(
              destinationX,
              destinationY,
              static_cast<owl::gfx::BGRA>(pixelColor)
            );
          }
        }
      }

      void blit(owl::platform::Window& window, const Canvas& canvas, std::uint8_t pixelSize) {
        const unsigned int canvasW{ canvas.Width() };
        const unsigned int canvasH{ canvas.Height() };
        const unsigned int visibleWidth{ std::min(canvasW, window.width / 2) };
        const unsigned int visibleHeight{ std::min(canvasH, window.height / 2) };
        const unsigned int sourceX{ (canvasW - visibleWidth) / 2 };
        const unsigned int sourceY{ (canvasH - visibleHeight) / 2 };

        for (std::uint32_t y{}; y < visibleHeight; y++) {
          for (std::uint32_t x{}; x < visibleWidth; x++) {
            const std::uint32_t sourceIndex{
              (sourceY + y) * canvasW + (sourceX + x)
            };
            const RGBA pixel{ canvas.Pixels()[sourceIndex] };

            drawPixel(window, pixelSize, pixel, x, y);
          }
        }
      }
    };

    void GameEngine::Run() {
      using owl::platform::State;
      using owl::platform::Window;

      State state;
      state.PopulateGlobals();

      const std::uint32_t windowWidth{
        static_cast<std::uint32_t>(config.width) * config.pixelSize
      };
      const std::uint32_t windowHeight{
        static_cast<std::uint32_t>(config.height) * config.pixelSize
      };

      Window window{ state, windowWidth, windowHeight };

      quit = false;

      try {
        OnCreate();

        double deltaTime{};
        Timer timer;
        timer.Reset();
        while(!quit && window.BeginFrame()) {
          deltaTime = std::clamp(timer.Elapsed(), 0.0, 0.25);
          timer.Reset();

          OnUpdate(deltaTime);
          blit(window, canvas, config.pixelSize);
          window.Present();
        }
      } catch (...) {
        OnDestroy();
        throw;
      }

      OnDestroy();
    }
  };
};
