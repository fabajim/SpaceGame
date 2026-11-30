#include "../include/GamePlay.hpp"
#include "../include/Definitions.hpp"
#include <algorithm>


GamePlay::GamePlay(GameContext& context) 
  : State(context) {}

void GamePlay::Init() {
  
  initVars();
  initAssets();
  initPlayer();
  initText();
}

void GamePlay::initText() {

	std::stringstream strStrm;
	strStrm << "Points: " << points << '\n' 
          << "Health: " << player->getHealth() << '\n';

	gameText.setFont(context.assets.GetFont("FONT"));
	gameText.setCharacterSize(20);
	gameText.setFillColor(sf::Color::Red);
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
  starSpeed = -700.f;
	points = 0;
	maxPoints = points;
  isGameOver = false;
  gameOverTimer = 0.0f;
  gameOverDelay = 2.5f;
  triggerPressed = false;
  enemyKillCount = 0;
}

void GamePlay::initAssets() {
 
  context.assets.LoadTexture("PLAYER", PLAYER);

  context.assets.LoadTexture("DEAD", PLAYER_DEAD);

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
  /*
   * User moves based on W,A,S,D keys. Pressing key updates
   * playerInput vector for a directonal move.
   * Left mouse click fires player laser.
   */

  playerInput = {0.f, 0.f};
  triggerPressed = false;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    playerInput.x -= 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    playerInput.x += 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    playerInput.y -= 1.f;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    playerInput.y += 1.f;

  if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    triggerPressed = true;

}

void GamePlay::Update(float dt) {

  if (isGameOver) {
    // delay state to stop sudden change to game over state. 
    updatePlayer(dt);
    gameOverTimer += dt;


    if (gameOverTimer >= gameOverDelay) {

      context.stateMachine.AddState(
        std::make_unique<GameOverScreen>(context, enemyKillCount)
      );
    }

    return;
  }

  updatePlayer(dt);
  updateLaser(dt);
  updateStars(dt);
  updateEnemy(dt);
  updateText();
}

void GamePlay::updatePlayer(float dt) {
  /*
   * Checks players health and game over status.
   * If healtch at 0 or game over triggered by too many enemies escaping
   * then mark player as destroyed.
   * If not update player sprite if needed and laser cooldouwn.
   */

  if (player->getHealth() <= 0)
    isGameOver = true;

  if (isGameOver) {

    player->destroy();

    player->updateSprite(
      context.assets.GetTexture("DEAD")
    );

    return;
  }

  player->updateLaserCooldown(dt);

  const float speed = 200.f;

  player->move(
    playerInput.x * speed * dt,
    playerInput.y * speed * dt
  );

	//fire laser
	if (triggerPressed && player->canFireLaser()) {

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
          
          enemyKillCount++;
					updatePoints(1);
          updateEnemySpeed();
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

		star->moveStar(starSpeed * dt);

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

void GamePlay::updateEnemySpeed() {
  
  if (enemyKillCount > 0 && 
      enemyKillCount % 3 == 0) {

    enemySpeed -= 25.f;
    starSpeed -= 25.f;
  }

  if (enemyKillCount > 0 &&
      enemySpawnTimeMax > 50.f &&
      enemyKillCount % 5 == 0) {

    enemySpawnTimeMax -= 50.f;
  }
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
    // check for collision with player
		else if (e->getBounds().intersects(player->getBounds())) {

      player->updateHealth();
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

	ss << "Points: " << showPoints << '\n' <<
      "Health: " << player->getHealth() << '\n';

	gameText.setString(ss.str());
}

void GamePlay::updatePoints(int amount) {
  points+=amount;
  
  if (points <= 0) {
    isGameOver = true;
  }
}

void GamePlay::Draw(float dt) {

 context.window.clear(sf::Color::Black);

 context.window.draw(player->getSprite());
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

