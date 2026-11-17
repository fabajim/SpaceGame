cmake_minimum_required(VERSION 3.16)

project(SpaceGame)

set(CMAKE_CXX_STANDARD 17)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SpaceGame
  src/main.cpp
  src/StateMachine.cpp
  src/Game.cpp
  src/Player.cpp
  src/Entity.cpp
  src/Enemy.cpp
  src/Laser.cpp
  src/Stars.cpp
)

target_include_directories(SpaceGame PRIVATE include)

file(COPY ${CMAKE_SOURCE_DIR}/Textures
  DESTINATION ${CMAKE_BINARY_DIR})

target_link_libraries(SpaceGame
  sfml-graphics
  sfml-window
  sfml-system
)
