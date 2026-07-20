#pragma once

#include "SFML/System/Vector2.hpp"
#include <cstdint>
struct Smoke {

  Smoke() = delete;
  Smoke(const sf::Vector2f pos) : position(pos) {};
  Smoke &operator=(const Smoke &) = default;
  Smoke &operator=(Smoke &&) = default;
  Smoke(const Smoke &) = default;
  Smoke(Smoke &&) = default;
  static constexpr sf::Vector2f velocity = {0.0, -2.0};
  static constexpr std::uint16_t time_until_death = 2000;
  std::uint16_t current_time = 0;
  bool alive = true;
  sf::Vector2f position;
};