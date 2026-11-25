cmake_minimum_required(VERSION 3.16)

project(SpaceGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SpaceGame
  src/main.cpp
  src/AssetManager.cpp
  src/StateMachine.cpp
  src/SplashState.cpp
  src/Game.cpp
  src/MainMenu.cpp
  src/GamePlay.cpp
  src/GameOverScreen.cpp
  src/Player.cpp
  src/Entity.cpp
  src/Enemy.cpp
  src/Laser.cpp
  src/Stars.cpp
)

target_include_directories(SpaceGame PRIVATE include)

file(COPY ${CMAKE_SOURCE_DIR}/Assets
  DESTINATION ${CMAKE_BINARY_DIR})

target_link_libraries(SpaceGame
  sfml-graphics
  sfml-window
  sfml-system
)


