#pragma once

#include "GameContext.hpp"
#include <SFML/System/Time.hpp>

class State {
  protected:
    GameContext& context;

  public:
    State(GameContext& context)
      : context(context) {}
    virtual ~State() = default;

    virtual void Init() = 0;
    virtual void HandleInput(const sf::Event& event) {}
    virtual void Update(float dt) = 0;
    virtual void Draw(float dt) = 0;

    virtual void Pause() {};
    virtual void Start() {};
};
  

