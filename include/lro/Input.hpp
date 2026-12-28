#ifndef LORE_INPUT_HPP
#define LORE_INPUT_HPP

namespace owl { namespace platform{ struct KeyState; }; };

namespace lore {
  namespace input {
    struct KeyState {
      bool pressed{};
      bool released{};
      bool held{};

      KeyState() = default;
      KeyState(owl::platform::KeyState);
    };
  };
};

#endif // !LORE_INPUT_HPP
