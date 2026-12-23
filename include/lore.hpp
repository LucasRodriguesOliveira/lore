#ifndef LORE_H
#define LORE_H

// std
#include <concepts>  // std::derived_from
#include <exception> // std::exception
#include <cstdlib>   // EXIT_SUCCESS, EXIT_FAILURE
#include <iostream>  // std::cerr

// lro
#include <lro/Engine.hpp>
#include "lro/Shapes.hpp"

namespace lore {
  using engine::GameEngine;
  using shape::Point;
  using shape::Line;
  using shape::Triangle;
  using shape::Rectangle;
  using shape::Circle;

  template <std::derived_from<GameEngine> Game>
  int Start(
    [[ maybe_unused ]] int argc,
    [[ maybe_unused ]] char** argv
  ) try {
    Game game;
    game.Run();

    return EXIT_SUCCESS;
  } catch (const std::exception& e) {
    std::cerr << "[lore:error] " << e.what() << '\n';
    return EXIT_FAILURE;
  }
};

#endif //!LORE_H
