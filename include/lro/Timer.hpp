#ifndef LORE_ENGINE_TIMER_HPP
#define LORE_ENGINE_TIMER_HPP

#include <chrono> // std::chrono

namespace lore {
  namespace engine {
    class Timer {
    private:
      using Clock  = std::chrono::steady_clock;
      using Second = std::chrono::duration<double, std::ratio<1>>;

      std::chrono::time_point<Clock> beg{ Clock::now() };

    public:
      void Reset() { beg = Clock::now(); }

      double Elapsed() {
        return std::chrono::duration_cast<Second>(Clock::now() - beg).count();
      }
    };
  };
};

#endif // !LORE_ENGINE_TIMER_HPP
