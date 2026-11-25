#pragma once

#include "Definitions.hpp"
#include "Game.hpp"
#include "MainMenu.hpp"
#include "GameContext.hpp"
#include "State.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Sprite.hpp>

class GameOverScreen : public State {
  public:
    GameOverScreen(GameContext& context);
    void Init();
    void HandleInput(const sf::Event& evetn) override;
    void Update(float dt) {}
    void Draw(float dt);

  private:
    sf::Sprite gameOverSprite;
    sf::Sprite mainMenuSprite;
    sf::Sprite exitSprite;
    
    bool mainMenuButtonPressed = false;
};
