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
  
  // gets the splash state set up in the state machine.
  context.stateMachine.ProcessStateChange();

  while(context.window.isOpen()) {


    dt = clock.restart().asSeconds();

    if (dt > 0.1f) 
      dt = 0.1f;

    sf::Event event;
    bool stateChange = false;

    while (context.window.pollEvent(event)) {
      
      if (event.type == sf::Event::Closed) {

        context.window.close();
      }
      else if (!stateChange) {

        context.stateMachine.GetCurState()->HandleInput(event);

        stateChange = context.stateMachine.HasPendingChange();
      }
    }

    context.stateMachine.ProcessStateChange();
    context.stateMachine.GetCurState()->Update(dt);
    context.stateMachine.GetCurState()->Draw(dt);
  }
}
