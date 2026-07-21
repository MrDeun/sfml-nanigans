
#include "Rocket.hpp"
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Color.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderStates.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Shape.hpp"
#include "Smoke.hpp"
#include <algorithm>
#include <execution>
#include <print>
#include <vector>
struct World {

  sf::RenderWindow &window;

  static constexpr std::uint32_t world_width = 1920;
  static constexpr std::uint32_t world_height = 1080;

  sf::RectangleShape rocket_shape = sf::RectangleShape({40, 40});
  sf::CircleShape smoke_shape = sf::CircleShape(80.0f);
  std::vector<Rocket> rockets;
  std::vector<Smoke> smokes;

  World(sf::RenderWindow &_window) : window(_window) {
    rocket_shape.setFillColor(sf::Color::White);
    smoke_shape.setFillColor({70, 70, 70, 20});
  };

  void initWorld();
  void updateWorld();
  void spawnNewRocket();
  void renderWorld();
};