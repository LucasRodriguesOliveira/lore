#ifndef LORE_ENGINE_CONFIG_H
#define LORE_ENGINE_CONFIG_H

#include <string>  // std::string
#include <cstdint> // std:uint32_t

namespace lore {
  namespace engine {
    struct Config {
      std::string   title{ "Lore Game Engine" };
      std::uint16_t width{ 256 };
      std::uint16_t height{ 144 };
      std::uint8_t pixelSize{ 4 };
    };
  };
};

#endif // !LORE_ENGINE_CONFIG_H
