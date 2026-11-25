#include "../include/MainMenu.hpp"
#include "../include/Definitions.hpp"
#include "../include/GamePlay.hpp"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>
#include <cmath>
#include <iostream>

MainMenu::MainMenu(GameContext& context) 
  : State(context) {}

void MainMenu::Init() {

  context.assets.LoadTexture("TITLE", TITLE);
  
  context.assets.LoadTexture("PLAY_BUTTON", PLAY_BUTTON);
  
  title_sprite.setTexture(context.assets.GetTexture("TITLE"));
  
  play_button_sprite.setTexture(context.assets.GetTexture("PLAY_BUTTON"));

  title_sprite.setOrigin(title_sprite.getGlobalBounds().width / 2,
                         title_sprite.getGlobalBounds().height / 2);
  
  title_sprite.setPosition(context.window.getSize().x / 2.f, 50.f);

  play_button_sprite.setOrigin(play_button_sprite.getGlobalBounds().width / 2,
                               play_button_sprite.getGlobalBounds().height / 2);
  
  play_button_sprite.setPosition(context.window.getSize().x / 2.f,
                                 context.window.getSize().y / 2.f);
}

void MainMenu::HandleInput(const sf::Event& event) {
  
  sf::FloatRect boundry = play_button_sprite.getGlobalBounds();
     
  if (event.type != sf::Event::MouseButtonPressed &&
      event.mouseButton.button != sf::Mouse::Left)
    return;

  sf::Vector2f mousePos(
    static_cast<float>(event.mouseButton.x),
    static_cast<float>(event.mouseButton.y)
  );

  playPressed = boundry.contains(mousePos);

  if (event.type == sf::Event::MouseButtonReleased &&
      event.mouseButton.button == sf::Mouse::Button::Left &&
      playPressed) {

    context.stateMachine.AddState(
      std::make_unique<GamePlay>(context),
      false
    );

  }

  playPressed = false;
}

void MainMenu::Draw(float dt) {

  context.window.clear(sf::Color::Black);
  
  context.window.draw(title_sprite);
  
  context.window.draw(play_button_sprite);
  
  context.window.display();
}
