#include "../include/MainMenu.hpp"
#include "../include/Definitions.hpp"
//#include "../include/GamePlay.hpp"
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

void MainMenu::HandleInput() {
  
  sf::Event ev;
  
  while (context.window.pollEvent(ev)) {
    
    if (sf::Event::Closed == ev.type) {
      context.window.close();
    }
  }

  if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
    
    sf::Vector2f mouse = context.window.mapPixelToCoords(
        sf::Mouse::getPosition(context.window));
    
    sf::FloatRect boundry = play_button_sprite.getGlobalBounds();
    
    if (boundry.contains(mouse)) {
      std::cout << "Button Pressed!" << std::endl;
      //context.state_manager.AddState(
        //  std::unique_ptr<State>(new GamePlay(data)));
    }
  }
}

void MainMenu::Update(float dt) {
  // button pressed
}

void MainMenu::Draw(float dt) {
  context.window.clear(sf::Color::Black);
  context.window.draw(title_sprite);
  context.window.draw(play_button_sprite);
  context.window.display();
}
