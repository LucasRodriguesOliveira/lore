// std
#include <cstddef>   // std::size_t
#include <algorithm> // std::clamp

// owl
#include <lro/owl.hpp>
#include <span>

// lore
#include "lro/Engine.hpp"
#include "lro/RGBA.hpp"
#include "lro/Timer.hpp"
#include "lro/gfx/BGRA.hpp"

namespace lore {
  namespace engine {
    namespace {
      void blit(owl::platform::Window& window, const Canvas& canvas) {
        const unsigned int scale{ std::max(1u, std::min(window.width / canvas.width, window.height / canvas.height)) };
        const unsigned int offsetX{ (window.width - canvas.Width() * scale) / 2 };
        const unsigned int offsetY{ (window.height - canvas.Height() * scale) / 2 };
        const std::span<const RGBA> pixels{ canvas.Pixels() };

        for (std::uint32_t canvasY{}; canvasY < canvas.Height(); canvasY++) {
          for (std::uint32_t canvasX{}; canvasX < canvas.Width(); canvasX++) {
            const RGBA pixel{
              pixels[static_cast<size_t>(canvasY) * canvas.Width() + canvasX]
            };

            window.Draw(
              offsetX + canvasX * scale,
              offsetY + canvasY * scale,
              static_cast<owl::gfx::BGRA>(pixel)
            );
          }
        }
      }
    };

    void GameEngine::Run() {
      using namespace owl::platform;

      State state;
      state.PopulateGlobals();

      Window window{ state, config.width * config.pixelSize, config.height * config.pixelSize };

      quit = false;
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

      OnDestroy();
    }
  };
};
