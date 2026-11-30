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

    sf::Vector2f playerInput{ 0.f, 0.f };

	  bool  mouseHeld; 
    bool  triggerPressed;
	  float enemySpawnTimeMax;
	  float enemySpawnTime;
	  float enemySpeed;
	  float starSpawnMax;
	  float starSpawnTimer;
	  int   maxStars;
    float starSpeed;
	  int   points;
    int   enemyKillCount;
	  int   maxPoints;
    bool  isGameOver;
    float gameOverTimer;
    float gameOverDelay;

    void initPlayer();
    void initAssets();
    void initVars();
    void initText();
    void initStars();

    void eventUpdate();
    void updatePlayer(float dt);
    void updateLaser(float dt);
    void updateEnemy(float dt);
    void updateStars(float dt);
    void updatePoints(int amount);
    void updateEnemySpeed();
    void updateText();

  public:
    GamePlay(GameContext& context);
    virtual ~GamePlay() = default;

    void Init();
    void HandleInput(const sf::Event& event) override;
    void Update(float dt);
    void Draw(float dt);
};
