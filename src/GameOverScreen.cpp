#include "../include/GameOverScreen.hpp"
#include "../include/Definitions.hpp"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Mouse.hpp>
#include <iostream>

GameOverScreen::GameOverScreen(GameContext& context) 
  : State(context) {}

void GameOverScreen::Init() {

  context.assets.LoadTexture("GAME_OVER", GAME_OVER);
  context.assets.LoadTexture("MENU_BUTTON", MENU_BUTTON);
  context.assets.LoadTexture("EXIT_BUTTON", EXIT_BUTTON);
  
  gameOverSprite.setTexture(context.assets.GetTexture("GAME_OVER"));
  mainMenuSprite.setTexture(context.assets.GetTexture("MENU_BUTTON"));
  exitSprite.setTexture(context.assets.GetTexture("EXIT_BUTTON"));

  gameOverSprite.setOrigin(
      gameOverSprite.getGlobalBounds().width / 2,
      gameOverSprite.getGlobalBounds().height / 2
  );
  
  gameOverSprite.setPosition(context.window.getSize().x / 2.f, 50.f);

  mainMenuSprite.setOrigin(
      mainMenuSprite.getGlobalBounds().width / 2,
      mainMenuSprite.getGlobalBounds().height / 2
  );
  
  mainMenuSprite.setPosition(
      context.window.getSize().x / 2.f,
      context.window.getSize().y / 2.f
  );

  float padding = 20.f;

  exitSprite.setOrigin(
    exitSprite.getGlobalBounds().width / 2.f,
    exitSprite.getGlobalBounds().height / 2.f
  );

  exitSprite.setPosition(
    mainMenuSprite.getPosition().x,
    mainMenuSprite.getPosition().y +
      mainMenuSprite.getGlobalBounds().height / 2.f +
      exitSprite.getGlobalBounds().height / 2.f + 
      padding
  );
}

void GameOverScreen::HandleInput(const sf::Event& event) {
  
   
  sf::FloatRect menuBoundry = mainMenuSprite.getGlobalBounds();
  sf::FloatRect exitBoundry = exitSprite.getGlobalBounds();

  if (event.type != sf::Event::MouseButtonPressed &&
      event.mouseButton.button != sf::Mouse::Left)
    return;

  sf::Vector2f mousePos(
    static_cast<float>(event.mouseButton.x),
    static_cast<float>(event.mouseButton.y)
  );

  mainMenuButtonPressed = menuBoundry.contains(mousePos);

  if (event.type == sf::Event::MouseButtonReleased &&
      event.mouseButton.button == sf::Mouse::Button::Left &&
      mainMenuButtonPressed) {

    context.stateMachine.PopCurState();
  }

  else if (exitBoundry.contains(mousePos)) {

    context.window.close();
  }


  mainMenuButtonPressed = false;
}

void GameOverScreen::Draw(float dt) {

  context.window.clear(sf::Color::Black);
  
  context.window.draw(gameOverSprite);
  
  context.window.draw(mainMenuSprite);

  context.window.draw(exitSprite);
  
  context.window.display();
}
