#pragma once

#include "Game.hpp"
#include "State.hpp"
#include "GameContext.hpp"
#include <SFML/Graphics.hpp>


class SplashState : public State {
public:
  SplashState(GameContext& context);
  virtual ~SplashState() = default;

  void Init();
  void HandleInput();
  void Update(float dt);
  void Draw(float dt);

private:
  sf::Clock clock;
  sf::Sprite logo;
};
