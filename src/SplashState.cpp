#include "../include/SplashState.hpp"
#include "../include/Definitions.hpp"
//#include "../include/MainMenu.hpp"
#include <SFML/Window/Event.hpp>
#include <iostream>

SplashState::SplashState(GameContext& context) 
  : State(context) {
  }

void SplashState::Init() {


  context.assets.LoadTexture("SPLASH", SPLASH_STATE_LOGO);

  logo.setTexture(context.assets.GetTexture("SPLASH"));
  
  logo.setOrigin(logo.getGlobalBounds().width / 2,
                 logo.getGlobalBounds().height / 2);
  
  logo.setPosition(context.window.getSize().x / 2.f,
                   context.window.getSize().y / 2.f);
}

void SplashState::HandleInput() {
  sf::Event ev;

  while (context.window.pollEvent(ev)) {
    if (sf::Event::Closed == ev.type) {
      context.window.close();
    }
  }
}

void SplashState::Update(float dt) {
  if (clock.getElapsedTime().asSeconds() > SPLASH_STATE_SHOW_TIME) {
    std::cout << "Go to main menu" << std::endl;
    //context.state_manager.AddState(
      //  std::unique_ptr<State>(new MainMenu(context)));
  }
}

void SplashState::Draw(float dt) {
  context.window.clear(sf::Color::Black);
  context.window.draw(logo);
  context.window.display();
}
