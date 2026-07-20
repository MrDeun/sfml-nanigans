
#include "SFML/System/Vector2.hpp"
#include <cstdint>
struct Rocket {
  sf::Vector2f position;
  sf::Vector2f velocity;

  static constexpr std::uint16_t timeUntilSmokeSpawn = 40;
  std::uint16_t current_time = 0;
};