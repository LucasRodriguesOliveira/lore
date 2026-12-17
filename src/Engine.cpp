// std
#include <algorithm> // std::clamp

// owl
#include <lro/owl.hpp>

// lore
#include "lro/Engine.hpp"
#include "lro/Timer.hpp"

namespace lore {
  namespace engine {
    void GameEngine::Run() noexcept {
      using namespace owl::platform;

      State state;
      state.PopulateGlobals();

      Window window{ state, config.width * config.pixelSize, config.height * config.pixelSize };

      quit = false;
      OnCreate();

      double deltaTime{};
      Timer t;

      while(!quit && window.BeginFrame()) {
        OnUpdate(deltaTime);
        window.Present();
        deltaTime = std::clamp(t.Elapsed(), 0.0, 0.25);
      }

      OnDestroy();
    }
  };
};
