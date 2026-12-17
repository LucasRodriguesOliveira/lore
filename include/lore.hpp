#ifndef LORE_H
#define LORE_H

// std
#include <concepts>  // std::derived_from
#include <exception> // std::exception
#include <cstdlib>   // EXIT_SUCCESS, EXIT_FAILURE
#include <iostream>  // std::cerr

// lro
#include <lro/Engine.hpp>

namespace lore {
  using namespace engine;

  template <std::derived_from<GameEngine> Game>
  int Start(
    [[ maybe_unused ]] int argc,
    [[ maybe_unused ]] const char** argv
  ) try {
    Game game;
    game.Run();

    return EXIT_SUCCESS;
  } catch (std::exception e) {
    std::cerr << "[lore:error] " << e.what() << '\n';
    return EXIT_FAILURE;
  }

  enum class Color {
    BLACK          = 0x000000,
    DARK_BLUE      = 0x00007F,
    DARK_GREEN     = 0x007F00,
    DARK_RED       = 0x7F0000,
    DARK_COFFEE    = 0x2B2118,
    LIGHT_BLUE     = 0x3636F7,
    LIGHT_GREEN    = 0x36F736,
    LIGHT_RED      = 0xF73636,
    MOLTEN_LAVA    = 0x6F1A07,
    PLATINUM       = 0xECF0F1,
    IVORY_MIST     = 0xF7F3E3,
    COPPER         = 0xA8763E,
    CHOCOLATE_PLUM = 0x64403E,
    TAUPE_GREY     = 0x6C6061,
    GREY_OLIVE     = 0x838E83,
    ASH_GREY       = 0xB2BCAA,
    FERN           = 0x537A5A,
    CELADON        = 0x9AE19D,
    IRON_GREY      = 0x474A48,
    GRAPHITE       = 0x2C302E,
    AQUAMARINE     = 0x9CFFD9,
    ICY_BLUE       = 0xA9CEF4,
    BLUSH_ROSE     = 0xC96480,
    YELLOW         = 0xF6F930,
    TOMATO         = 0xF06449,
    SKY_AQUA       = 0x5BC3EB,
    SCARLET_RUSH   = 0xDA2C38,
    WHITE          = 0xFFFFFF
  };
};

#endif //!LORE_H
