#pragma once
#include <SFML/System/Time.hpp>

namespace FabaJimEngine {
  class State {
    public:
      State() {};
      virtual ~State() {};

      virtual void Init() = 0;
      virtual void HandleInput() = 0;
      virtual void Update(float dt) = 0;
      virtual void Draw(float dt) = 0;

      virtual void Pause() {};
      virtual void Start() {};
  };
} // namespace FabaJimEngine
  

