#pragma once
#include <SFML/System/Time.hpp>

class State {
  public:
    State() = default;
    virtual ~State() = default;

    virtual void Init() = 0;
    virtual void HandleInput() = 0;
    virtual void Update(float dt) = 0;
    virtual void Draw(float dt) = 0;

    virtual void Pause() {};
    virtual void Start() {};
};
  

