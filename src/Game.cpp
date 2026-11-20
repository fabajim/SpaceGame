#include "../include/Game.hpp"

Game::Game() {

	context.window.create(
      sf::VideoMode(800, 600), "Defend Earth", sf::Style::Close | sf::Style::Titlebar
  );

  auto desktop = sf::VideoMode::getDesktopMode();

  int x = (desktop.width - 800) / 2;
  int y = (desktop.height - 600) / 2;
  
  context.window.setPosition({x,y});
	context.window.setFramerateLimit(120);
	context.window.setVerticalSyncEnabled(false);

  context.stateMachine.AddState(
      std::make_unique<SplashState>(context)
  );
}

void Game::Run() {

  while(context.window.isOpen()) {
    context.stateMachine.ProcessStateChange();
    dt = clock.restart().asSeconds();

    if (dt > 0.1f) 
      dt = 0.1f;

    //context.window.clear();
    
    State* currentState = context.stateMachine.GetCurState();

    if (currentState) {
      currentState->HandleInput();
      currentState->Update(dt);
      currentState->Draw(dt);
    }
  }
}
