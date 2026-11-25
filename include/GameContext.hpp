#pragma once

#include <SFML/Graphics.hpp>
#include "StateMachine.hpp"
#include "AssetManager.hpp"

struct GameContext
{
    sf::RenderWindow window;
    AssetManager assets;
    StateMachine stateMachine;
};


