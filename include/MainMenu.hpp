#pragma once

#include "Definitions.hpp"
#include "Game.hpp"
#include "GameContext.hpp"
#include "State.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Sprite.hpp>

class MainMenu : public State {
  public:
    MainMenu(GameContext& context);
    void Init();
    void HandleInput(const sf::Event& event) override;
    void Update(float dt) {}
    void Draw(float dt);

  private:
    sf::Sprite title_sprite;
    sf::Sprite play_button_sprite;

    bool playPressed = false;
};
