#include "../include/GamePlay.hpp"
#include "../include/Definitions.hpp"
#include <algorithm>


GamePlay::GamePlay(GameContext& context) 
  : State(context) {
  }

void GamePlay::Init() {
  
  initVars();
  initAssets();
  initText();
  initPlayer();
}

void GamePlay::initText() {

	std::stringstream strStrm;
	strStrm << "Points: " << points << '\n';

	gameText.setFont(context.assets.GetFont("FONT"));
	gameText.setCharacterSize(20);
	gameText.setFillColor(sf::Color::White);
	gameText.setString(strStrm.str());
}

void GamePlay::initPlayer() {

	player = std::make_unique<Player>(
      context.assets.GetTexture("PLAYER")
      );
}

void GamePlay::initVars()
{
	mouseHeld = false;
	enemySpawnTimeMax = 700.f;
	enemySpawnTime = enemySpawnTimeMax;
	enemySpeed = -200.f;
	starSpawnMax = 8.f;
	starSpawnTimer = starSpawnMax;
	maxStars = 18;
	points = 0;
	maxPoints = points;
}

void GamePlay::initAssets() {
 
  context.assets.LoadTexture("PLAYER", PLAYER);

  context.assets.LoadTexture("STAR", STAR);

  context.assets.LoadTexture("LASER", LASER);

  context.assets.LoadTexture("ENEMY", ENEMY);

  context.assets.LoadFont("FONT", FONT);
}

void GamePlay::initStars() {
  stars.push_back(std::make_unique<Stars>(
        context.assets.GetTexture("STAR")
  ));
}

void GamePlay::HandleInput(const sf::Event& event) {
  // sf::Event ev;
  // 
  // while (context.window.pollEvent(ev)) {
  //   
  //   if (sf::Event::Closed == ev.type) {
  //     context.window.close();
  //   }
  // }
}

void GamePlay::Update(float dt) {
  updatePlayer(dt);
  updateLaser(dt);
  updateStars(dt);
  updateEnemy(dt);
  updateText();
}

void GamePlay::updatePlayer(float dt) {
  player->updateLaserCooldown(dt);

  const float speed = 200.f;
    //Move Left
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		player->move(-speed * dt, 0.f);
	//Move Right
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		player->move(speed * dt, 0.f);
	//Move UP
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		player->move(0.f, -speed * dt);
	//Move Down
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		player->move(0.f, speed * dt);

	//fire laser
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && player->canFireLaser()) {

	  if (mouseHeld == false) {

	 	  mouseHeld = true;
	 		laser.push_back(std::make_unique<Laser>(
            context.assets.GetTexture("LASER"),
	 					player->getPos().x, 
            player->getPos().y,  
            speed + 100.f
      ));

	 	} else {
	 		mouseHeld = false;
	 	}
	}
}

void GamePlay::updateLaser(float dt) {

	for (auto& l : laser) {
		
    l->update(dt);

		if (l->getBounds().left + l->getBounds().width > context.window.getSize().x) 
      l->destroy();
    
    else {
      // check with collision with enemy
			for (auto& e : enemy) {

				if (l->getBounds().intersects(e->getBounds())) {

					updatePoints(1);
          e->destroy();
          l->destroy();
				}
			}
    }

	}

   // Erase and remove lasers
  laser.erase(
      std::remove_if(laser.begin(), laser.end(),
        [](const std::unique_ptr<Laser>& e) {
          return e->isDead();
        }),
      laser.end()
  );
   
}

void GamePlay::updateStars(float dt) {
	// spawn stars
	if (stars.size() < maxStars) {

		if (starSpawnTimer >= starSpawnMax) {

			initStars();
			starSpawnTimer = 0.f;

		} else {

			starSpawnTimer += 1.f;
		}
	}

	// Move Stars
	for (auto& star : stars) {

		star->moveStar(dt);

		if (star->getBounds().left + star->getBounds().width < 0) {
      star->destroy();
		}
	}

  stars.erase(
      std::remove_if(stars.begin(), stars.end(),
        [](const std::unique_ptr<Stars>& s) {
          return s->isDead();
        }),
      stars.end()); 
}

void GamePlay::updateEnemy(float dt) {
  
	if (enemySpawnTime >= enemySpawnTimeMax) {

    enemy.push_back(std::make_unique<Enemy>(
      context.assets.GetTexture("ENEMY"),
      enemySpeed
    ));

		enemySpawnTime = 0.f;
	}

  enemySpawnTime += 1.f;

  for (auto& e : enemy) {

    e->move(dt);

		if (e->getBounds().left + e->getBounds().width < 0) {
		
		  e->destroy();	
		  updatePoints(-1);
		}

		else if (e->getBounds().intersects(player->getBounds())) {
			updatePoints(-1);
      e->destroy();
		}
  }

  enemy.erase(
      std::remove_if(enemy.begin(), enemy.end(),
        [](const std::unique_ptr<Enemy>& e) {
          return e->isDead();
        }),
      enemy.end());
  
}

void GamePlay::updateText()
{
	//display score and enemies escaped
	std::stringstream ss;
  int showPoints = points;

  if (showPoints < 0)
    showPoints = 0;

	ss << "Points: " << showPoints << '\n';

	gameText.setString(ss.str());
}

void GamePlay::updatePoints(int amount) {
  points+=amount;
  updateGamePlay();
}

void GamePlay::updateGamePlay() {

  if (points <= 0) {
    // Gameover state
    //std::cout << "Game over" << std::endl;

    context.stateMachine.AddState(
      std::make_unique<GameOverScreen>(context)
    );
  }


}

void GamePlay::Draw(float dt) {

 context.window.clear(sf::Color::Black);

 context.window.draw(player->GetSprite());
 context.window.draw(gameText);

	for (auto& l : laser) {
		context.window.draw(l->getSprite());
	}
  
  for (auto& s : stars) {
    context.window.draw(s->getSprite());
  }

  for (auto& e: enemy) {
    context.window.draw(e->getSprite());
  }

 context.window.display();
}













/*
void GamePlay::initEnemy()
{
	//sf::FloatRect rect = { 80.f,100.f,80.f,80.f };
	enemy.push_back(std::make_unique<Enemy>(textures["ENEMY"], enemySpeed));
}

void GamePlay::initStar()
{
	stars.push_back(std::make_unique<Stars>(textures["STARS"]));
}

void GamePlay::subtractPoints()
{
	points -= 2;
	if (points < 0)
	{
		window->close();
		std::cout << "GamePlay over!\n";
	}
}

void GamePlay::updatePoints()
{
	points++;
	maxPoints = points;
	if (points % 2 == 0)
	{
		updateEnemySpeed(-0.2f);
	}
	if (points % 5 == 0)
	{
		updateEnemySpawnTime(-50.f);
	}
}

void GamePlay::updateEnemySpeed(float speed)
{
	enemySpeed += speed;
	// std::cout << "Enemy Speed " << enemySpeed << std::endl; debugging
}

void GamePlay::updateEnemySpawnTime(float time)
{
	if (enemySpawnTimeMax > 0)
	{
		enemySpawnTimeMax += time;

	}
	// std::cout << "Enemy Spawn Time " << enemySpawnTimeMax << std::endl; debugging
}

// Public Functions
GamePlay::GamePlay()
{
	initVars();
	initWindow();
	initTextures();
	initText();
	initPlayer();
}

GamePlay::~GamePlay() {}

int GamePlay::run()
{
	while (window->isOpen())
	{
		update();
		render();
	}
	return maxPoints;
}

void GamePlay::eventUpdate()
{
	sf::Event ev;
	while (window->pollEvent(ev))
	{
		// closing game with x or pressing escape
		if (ev.Event::type == sf::Event::Closed || 
			(ev.Event::KeyPressed && 
			ev.Event::key.code == sf::Keyboard::Escape)) {
			window->close();
		}
	}
}

void GamePlay::playerUpdate()
{
	// Player inputs for space ship.
    //Move Left
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		player->move(-1.f, 0.f);
	//Move Right
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		player->move(1.f, 0.f);
	//Move UP
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		player->move(0.f, -1.f);
	//Move Down
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		player->move(0.f, 1.f);

	//fire laser
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && player->canFireLaser())
	{
		if (mouseHeld == false)
		{
			mouseHeld = true;
			laser.push_back(std::make_unique<Laser>(textures["LASER"],
								  player->getPos().x, player->getPos().y, 1.f, 0.f, 3.f));
		}
		else
		{
			mouseHeld = false;
		}
	}
}

void GamePlay::laserUpdate() {

	for (auto& l : laser) {
		
    l->update();

		if (l->getBounds().left + l->getBounds().width > window->getSize().x) {

      l->destroy();

		} else {
			// Hitting an enemy
			for (auto& e : enemy) {
				if (l->getBounds().intersects(e->getBounds())) {

					updatePoints();
          e->destroy();
          l->destroy();

				}
			}
		}
	}
  
  // Erase and remove lasers
  laser.erase(
      std::remove_if(laser.begin(), laser.end(),
        [](const std::unique_ptr<Laser>& e) {
          return e->isDead();
        }),
      laser.end());
}

void GamePlay::enemyUpdate() {

	if (enemySpawnTime == enemySpawnTimeMax) {

		initEnemy();
		enemySpawnTime = 0.f;

	}

	enemySpawnTime += 1.f;

	//unsigned counter = 0;//used as an iterator
	for (auto& e : enemy) {	
		e->move();

		// set enemy for removal
		if (e->getBounds().left + e->getBounds().width < 0) {
		
		  e->destroy();	
			subtractPoints();
		}

		else if (e->getBounds().intersects(player->getBounds())) {
			subtractPoints();
      e->destroy();
		}
	}

  // erase enemy marked as destroyed

  enemy.erase(
      std::remove_if(enemy.begin(), enemy.end(),
        [](const std::unique_ptr<Enemy>& e) {
          return e->isDead();
        }),
      enemy.end());
}

void GamePlay::starUpdate()
{
	// spawn stars
	if (stars.size() < maxStars)
	{
		if (starSpawnTimer >= starSpawnMax)
		{
			initStar();
			starSpawnTimer = 0.f;
		} 
		else
		{
			starSpawnTimer += 1.f;
		}
	}
	// Move Stars
	for (auto& star : stars) {

		star->moveStar();

		if (star->getBounds().left + star->getBounds().width < 0) {
			//delete stars.at(counter);
      star->destroy();
		}
	}

   stars.erase(
      std::remove_if(stars.begin(), stars.end(),
        [](const std::unique_ptr<Stars>& e) {
          return e->isDead();
        }),
      stars.end()); 
}

void GamePlay::textUpdate()
{
	//display score and enemies escaped
	std::stringstream ss;

	ss << "Points: " << points << '\n';

	gameText.setString(ss.str());
}

void GamePlay::update()
{
	eventUpdate();
	textUpdate();
	playerUpdate();
	player->update();
	laserUpdate();
	enemyUpdate();
	starUpdate();
}

void GamePlay::renderText(sf::RenderTarget &target)
{
	target.draw(gameText);
}

void GamePlay::render()
{
	window->clear();

	renderText(*window);

	//Draw on the window
	player->render(*window);

	//render lasers
	for (auto& lasers : laser)
	{
		lasers->render(window.get());
	}

	//render enemy
	for (auto& enemies : enemy)
	{
		enemies->render(window.get());
	}

	// rebder stars
	for (auto& star : stars)
	{
		star->render(window.get());
	}

	window->display();
}
*/
