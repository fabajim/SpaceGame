#include "../include/Game.hpp"
#include <algorithm>

// Private Functions
void Game::initWindow()
{
	this->window = std::make_unique<sf::RenderWindow>(sf::VideoMode(800, 600), "Earth Defender", sf::Style::Close | sf::Style::Titlebar);
	this->window->setFramerateLimit(120);
	this->window->setVerticalSyncEnabled(false);
}

void Game::initText()
{
	this->gameText.setFont(this->font);
	this->gameText.setCharacterSize(20);
	this->gameText.setFillColor(sf::Color::White);
	this->gameText.setString("NONE");
}

void Game::initPlayer()
{
	this->player = std::make_unique<Player>();
}

void Game::initVars()
{
	this->mouseHeld = false;
	this->enemySpawnTimeMax = 700.f;
	this->enemySpawnTime = this->enemySpawnTimeMax;
	this->enemySpeed = -1.5f;
	this->starSpawnMax = 8.f;
	this->starSpawnTimer = this->starSpawnMax;
	this->maxStars = 18;
	this->points = 0;
	this->maxPoints = this->points;
}

void Game::initTextures()
{
	this->textures["STARS"] = new sf::Texture();
	this->textures["STARS"]->loadFromFile("/home/fabajim/projects/Game/SpaceGame/Textures/Stars.png");

	this->textures["LASER"] = new sf::Texture();
	this->textures["LASER"]->loadFromFile("/home/fabajim/projects/Game/SpaceGame/Textures/Laser.png");

	this->textures["ENEMY"] = new sf::Texture();
	this->textures["ENEMY"]->loadFromFile("/home/fabajim/projects/Game/SpaceGame/Textures/Enemy.png");

	if (!this->font.loadFromFile("roman_sd/Roman.ttf"))
		std::cout << "ERROR::GAME::INITTEXTURES::FAILD TO LOAD FONT\n";
}

void Game::initEnemy()
{
	//sf::FloatRect rect = { 80.f,100.f,80.f,80.f };
	this->enemy.push_back(std::make_unique<Enemy>(this->textures["ENEMY"], this->enemySpeed));
}

void Game::initStar()
{
	this->stars.push_back(std::make_unique<Stars>(this->textures["STARS"]));
}

void Game::subtractPoints()
{
	this->points -= 2;
	if (this->points < 0)
	{
		this->window->close();
		std::cout << "Game over!\n";
	}
}

void Game::updatePoints()
{
	this->points++;
	this->maxPoints = points;
	if (this->points % 2 == 0)
	{
		this->updateEnemySpeed(-0.2f);
	}
	if (this->points % 5 == 0)
	{
		this->updateEnemySpawnTime(-50.f);
	}
}

void Game::updateEnemySpeed(float speed)
{
	this->enemySpeed += speed;
	// std::cout << "Enemy Speed " << enemySpeed << std::endl; debugging
}

void Game::updateEnemySpawnTime(float time)
{
	if (this->enemySpawnTimeMax > 0)
	{
		this->enemySpawnTimeMax += time;

	}
	// std::cout << "Enemy Spawn Time " << enemySpawnTimeMax << std::endl; debugging
}

// Public Functions
Game::Game()
{
	this->initVars();
	this->initWindow();
	this->initTextures();
	this->initText();
	this->initPlayer();
}

Game::~Game() {}

int Game::run()
{
	while (this->window->isOpen())
	{
		this->update();
		this->render();
	}
	return this->maxPoints;
}

void Game::eventUpdate()
{
	sf::Event ev;
	while (this->window->pollEvent(ev))
	{
		// closing game with x or pressing escape
		if (ev.Event::type == sf::Event::Closed || 
			(ev.Event::KeyPressed && 
			ev.Event::key.code == sf::Keyboard::Escape)) {
			this->window->close();
		}
	}
}

void Game::playerUpdate()
{
	// Player inputs for space ship.
    //Move Left
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		this->player->move(-1.f, 0.f);
	//Move Right
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		this->player->move(1.f, 0.f);
	//Move UP
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		this->player->move(0.f, -1.f);
	//Move Down
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		this->player->move(0.f, 1.f);

	//fire laser
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && this->player->canFireLaser())
	{
		if (this->mouseHeld == false)
		{
			this->mouseHeld = true;
			this->laser.push_back(std::make_unique<Laser>(this->textures["LASER"],
								  this->player->getPos().x, this->player->getPos().y, 1.f, 0.f, 3.f));
		}
		else
		{
			this->mouseHeld = false;
		}
	}
}

void Game::laserUpdate() {

	for (auto& l : this->laser) {
		
    l->update();

		if (l->getBounds().left + l->getBounds().width > window->getSize().x) {

      l->destroy();

		} else {
			// Hitting an enemy
			for (auto& e : this->enemy) {
				if (l->getBounds().intersects(e->getBounds())) {

					this->updatePoints();
          e->destroy();
          l->destroy();

				}
			}
		}
	}
  
  // Erase and remove lasers
  this->laser.erase(
      std::remove_if(this->laser.begin(), this->laser.end(),
        [](const std::unique_ptr<Laser>& e) {
          return e->isDead();
        }),
      this->laser.end());
}

void Game::enemyUpdate() {

	if (this->enemySpawnTime == this->enemySpawnTimeMax) {

		this->initEnemy();
		this->enemySpawnTime = 0.f;

	}

	this->enemySpawnTime += 1.f;

	//unsigned counter = 0;//used as an iterator
	for (auto& e : this->enemy) {	
		e->move();

		// set enemy for removal
		if (e->getBounds().left + e->getBounds().width < 0) {
		
		  e->destroy();	
			this->subtractPoints();
		}

		else if (e->getBounds().intersects(player->getBounds())) {
			this->subtractPoints();
      e->destroy();
		}
	}

  // erase enemy marked as destroyed

  this->enemy.erase(
      std::remove_if(this->enemy.begin(), this->enemy.end(),
        [](const std::unique_ptr<Enemy>& e) {
          return e->isDead();
        }),
      this->enemy.end());
}

void Game::starUpdate()
{
	// spawn stars
	if (this->stars.size() < this->maxStars)
	{
		if (this->starSpawnTimer >= this->starSpawnMax)
		{
			this->initStar();
			this->starSpawnTimer = 0.f;
		} 
		else
		{
			this->starSpawnTimer += 1.f;
		}
	}
	// Move Stars
	for (auto& star : this->stars) {

		star->moveStar();

		if (star->getBounds().left + star->getBounds().width < 0) {
			//delete this->stars.at(counter);
      star->destroy();
		}
	}

   this->stars.erase(
      std::remove_if(this->stars.begin(), this->stars.end(),
        [](const std::unique_ptr<Stars>& e) {
          return e->isDead();
        }),
      this->stars.end()); 
}

void Game::textUpdate()
{
	//display score and enemies escaped
	std::stringstream ss;

	ss << "Points: " << this->points << '\n';

	this->gameText.setString(ss.str());
}

void Game::update()
{
	this->eventUpdate();
	this->textUpdate();
	this->playerUpdate();
	this->player->update();
	this->laserUpdate();
	this->enemyUpdate();
	this->starUpdate();
}

void Game::renderText(sf::RenderTarget &target)
{
	target.draw(this->gameText);
}

void Game::render()
{
	this->window->clear();

	this->renderText(*this->window);

	//Draw on the window
	this->player->render(*this->window);

	//render lasers
	for (auto& lasers : this->laser)
	{
		lasers->render(this->window.get());
	}

	//render enemy
	for (auto& enemies : this->enemy)
	{
		enemies->render(this->window.get());
	}

	// rebder stars
	for (auto& star : this->stars)
	{
		star->render(this->window.get());
	}

	this->window->display();
}
