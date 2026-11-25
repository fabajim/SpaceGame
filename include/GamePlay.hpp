#pragma once

#include<iostream>
#include <vector>
#include <ctime>
#include <sstream>
#include <fstream>
#include <memory>
#include <map>
#include <iostream>
#include "Player.hpp"
#include "Laser.hpp"
#include "Enemy.hpp"
#include "Stars.hpp"
#include "Game.hpp"
#include "State.hpp"
#include "GameContext.hpp"
#include "GameOverScreen.hpp"
#include <SFML/Graphics.hpp>


class GamePlay : public State {
  private:
    std::unique_ptr<Player> player;

    std::vector<std::unique_ptr<Laser>> laser;

    std::vector<std::unique_ptr<Enemy>> enemy;

    std::vector<std::unique_ptr<Stars>> stars;

    sf::Text gameText;

	  bool  mouseHeld; // keep laser from fireing in one continous line
	  float enemySpawnTimeMax;
	  float enemySpawnTime;
	  float enemySpeed;
	  float starSpawnMax;
	  float starSpawnTimer;
	  int   maxStars;
	  int   points;
	  int   maxPoints;

    void initPlayer();
    void initAssets();
    void initVars();
    void initText();
    //void initEnemy();
    void initStars();

    void eventUpdate();
    void updatePlayer(float dt);
    void updateLaser(float dt);
    void updateEnemy(float dt);
    void updateStars(float dt);
    void updatePoints(int amount);
    void updateText();
    void updateGamePlay();

  public:
    GamePlay(GameContext& context);
    virtual ~GamePlay() = default;

    void Init();
    void HandleInput(const sf::Event& event) override;
    void Update(float dt);
    void Draw(float dt);


};





/*
class GamePlay
{
private:
  std::unique_ptr<sf::RenderWindow> window;

	std::map<std::string, sf::Texture*> textures; //for each string there will be a texture.
	sf::Font font;
	sf::Text gameText;

	//player
	//Player* player;
  std::unique_ptr<Player> player;

	// lasers
	//std::vector<Laser*> laser;
  std::vector<std::unique_ptr<Laser>> laser;

	//Enemy
	//std::vector<Enemy*> enemy;
  std::vector<std::unique_ptr<Enemy>> enemy;

	//Stars
	//std::vector<Stars*> stars;
  std::vector<std::unique_ptr<Stars>> stars;

	void initWindow();
	void initText();
	void initPlayer();
	void initVars();
	void initTextures();
	void initEnemy();
	void initStar();

	void subtractPoints();
	void updatePoints();
	void updateEnemySpeed(float speed);
	void updateEnemySpawnTime(float time);

	bool mouseHeld; // keep laser from fireing in one continous line
	float enemySpawnTimeMax;
	float enemySpawnTime;
	float enemySpeed;
	float starSpawnMax;
	float starSpawnTimer;
	int maxStars;
	int points;
	int maxPoints;

public:
	GamePlay();
	virtual ~GamePlay();

	int run();
	//update and render the window
	void eventUpdate();
	void playerUpdate();
	void laserUpdate();
	void enemyUpdate();
	void starUpdate();
	void textUpdate();
	void update();

	void renderText(sf::RenderTarget& target);
	void render();


};
*/


