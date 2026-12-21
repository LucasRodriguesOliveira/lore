// std
#include <cstddef>   // std::size_t
#include <algorithm> // std::clamp

// owl
#include <cstdint>
#include <exception>
#include <lro/owl.hpp>
#include <span>

// lore
#include "lro/Engine.hpp"
#include "lro/RGBA.hpp"
#include "lro/Timer.hpp"
#include "lro/gfx/BGRA.hpp"
#include "lro/platform/State.hpp"
#include "lro/platform/Window.hpp"

namespace lore {
  namespace engine {
    namespace {
      void blit(owl::platform::Window& window, const Canvas& canvas) {
        const unsigned int canvasW{ canvas.Width() };
        const unsigned int canvasH{ canvas.Height() };
        const unsigned int scale{
          std::max(1u, std::min(
            window.width / canvasW,
            window.height / canvasH
          ))
        };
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

            window.Draw(
              x * scale,
              y * scale,
              static_cast<owl::gfx::BGRA>(pixel)
            );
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

        while(!quit && window.BeginFrame()) {
          deltaTime = std::clamp(timer.Elapsed(), 0.0, 0.25);
          timer.Reset();

          OnUpdate(deltaTime);
          blit(window, canvas);
          window.Present();
        }
      } catch (const std::exception&) {
        OnDestroy();
        throw;
      }

      OnDestroy();
    }
  };
};
