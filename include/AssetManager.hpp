#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <map>

class AssetManager {
public:
  AssetManager() {}
  ~AssetManager() = default;

  void LoadTexture(std::string name, std::string file_name);
  sf::Texture &GetTexture(std::string name);

  void LoadFont(std::string name, std::string file_name);
  sf::Font &GetFont(std::string name);

private:
  std::map<std::string, sf::Texture> game_textures;
  std::map<std::string, sf::Font> game_fonts;
};
