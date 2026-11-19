#include "../include/AssetManager.hpp"
#include <SFML/Graphics/Texture.hpp>
#include <iostream>

void AssetManager::LoadTexture(std::string name, std::string file_name) {
  sf::Texture texture;

  if (texture.loadFromFile(file_name)) {
    this->game_textures[name] = texture;
  } else {
    std::cout << "Texture faild to load!" << std::endl;
  }
}

sf::Texture &AssetManager::GetTexture(std::string name) {
  return this->game_textures.at(name);
}

void AssetManager::LoadFont(std::string name, std::string file_name) {
  sf::Font font;

  if (font.loadFromFile(file_name)) {
    this->game_fonts[name] = font;
  } else {
    std::cout << "Font faild to load!" << std::endl;
  }
}

sf::Font &AssetManager::GetFont(std::string name) {
  return this->game_fonts.at(name);
}
