#include "lro/Input.hpp"
#include <lro/platform/Input.hpp>

namespace lore {
  namespace input {
    KeyState::KeyState(owl::platform::KeyState state)
      : pressed{ state.pressed }, released{ state.released }, held{ state.held } {}
  };
};
