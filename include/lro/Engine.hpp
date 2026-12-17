#ifndef LORE_ENGINE_H
#define LORE_ENGINE_H

// std
#include <stdexcept> // std::invalid_argument

// lore
#include "lro/Config.hpp"

namespace lore {
  namespace engine {
    class GameEngine {
    private:
      Config config;
      bool quit{ false };

    protected:
      explicit GameEngine(Config config) {
        if (config.width == 0) {
          throw std::invalid_argument{ "Invalid screen width value. Cannot be 0 (Zero)." };
        } else if (config.height == 0) {
          throw std::invalid_argument{ "Invalid screen height value. Cannot be 0 (Zero)." };
        } else if (config.pixelSize == 0) {
          throw std::invalid_argument{ "Invalid screen pixel size value. Cannot be 0 (Zero)." };
        }

        this->config = config;
      }

      virtual ~GameEngine();

      GameEngine(const GameEngine&) = delete;
      GameEngine& operator=(const GameEngine&) = delete;

      virtual void OnUpdate(double deltaTime);
      virtual void OnCreate() {}
      virtual void OnDestroy() {}

    public:
      void Run() noexcept;
      void Quit() noexcept { quit = true; }
    };
  };
};

#endif // !LORE_ENGINE_H
