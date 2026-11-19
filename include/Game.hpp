#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <memory>
#include "GameContext.hpp"
#include "StateMachine.hpp"
#include "SplashState.hpp"
#include "AssetManager.hpp"
#include "State.hpp"


class Game {
  private:
    GameContext context;
    float dt = 0.0f;

  public:
    Game();
    virtual ~Game() = default;
    sf::Clock clock;
    void Run();
};
