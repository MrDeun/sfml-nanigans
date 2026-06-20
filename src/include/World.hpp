
#include "Rocket.hpp"
#include "SFML/Graphics/Color.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderStates.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Shape.hpp"
#include <algorithm>
#include <execution>
#include <print>
#include <vector>
struct World {

  sf::RenderWindow &window;

  const std::uint32_t world_width = 800;
  const std::uint32_t world_height = 600;

  sf::RectangleShape rocket_shape = sf::RectangleShape({20, 20});
  std::vector<Rocket> rockets;

  World(sf::RenderWindow &_window) : window(_window) {
    rocket_shape.setFillColor(sf::Color::White);
  };

  void initWorld() {
    auto local_width = world_width;
    rockets.resize(100);
    std::for_each(std::execution::par, rockets.begin(), rockets.end(),
                  [&local_width](Rocket &r) {
                    r.position = {0, static_cast<float>(std::rand() % 32 *
                                                        (local_width / 32))};
                    r.velocity = {5.0f + std::rand() % 100 / 100.f, 0};
                  });
  }

  void updateWorld() {
    auto local_width = world_width;
    std::for_each(std::execution::par, rockets.begin(), rockets.end(),
                  [&local_width](Rocket &r) {
                    r.position = r.position + r.velocity;
                    r.position.x = r.position.x > 800 ? r.position.x - 800.0f
                                                      : r.position.x;
                    // std::println("Pos: {} {}", r.position.x, r.position.y);
                  });
  }

  void renderWorld() {
    for (const auto &r : rockets) {
      rocket_shape.setPosition(r.position);
      window.draw(rocket_shape);
    }
  }
};