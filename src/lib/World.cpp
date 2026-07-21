#include "../include/World.hpp"
#include <algorithm>
#include <print>
#include <queue>

void World::initWorld() {
  auto local_width = world_width / 40;
  rockets.resize(200);
  std::for_each(std::execution::par, rockets.begin(), rockets.end(),
                [&local_width](Rocket &r) {
                  r.position = {
                      0, static_cast<float>(std::rand() % 40 * local_width)};
                  r.velocity = {5.0f + std::rand() % 100 / 50.f, 0};
                });
}

void World::spawnNewRocket() {
  auto local_width = world_width / 40;
  rockets.push_back([&local_width]() -> Rocket {
    Rocket r;
    r.position = {0, static_cast<float>(std::rand() % 40 * local_width)};
    r.velocity = {5.0f + std::rand() % 100 / 50.f, 0};
    return r;
  }());
}

void World::updateWorld() {
  auto local_width = world_width;
  std::queue<sf::Vector2f> new_smokes_to_add;
  std::for_each(std::execution::par, rockets.begin(), rockets.end(),
                [&local_width, &new_smokes_to_add](Rocket &r) {
                  r.current_time++;
                  if (r.current_time >= r.timeUntilSmokeSpawn) {
                    r.current_time = 0;
                    new_smokes_to_add.push(r.position);
                  }
                  r.position = r.position + r.velocity;
                  r.position.x =
                      r.position.x > static_cast<float>(local_width)
                          ? r.position.x - static_cast<float>(local_width)
                          : r.position.x;
                  // std::println("Pos: {} {}", r.position.x, r.position.y);
                  //   std::println("Time: {}", r.current_time);
                });
  while (!new_smokes_to_add.empty()) {
    auto pos = new_smokes_to_add.front();
    smokes.push_back(Smoke(pos));
    new_smokes_to_add.pop();
  }
  std::for_each(std::execution::par, smokes.begin(), smokes.end(),
                [](Smoke &s) {
                  s.position += s.velocity;
                  s.current_time++;
                  if (s.current_time >= s.time_until_death) {
                    s.alive = false;
                  }
                });
  std::erase_if(smokes, [](Smoke &s) { return !s.alive; });
}
void World::renderWorld() {
  for (const auto &s : smokes) {
    smoke_shape.setPosition(s.position);
    // std::println("Printing smoke at x={} y={}", s.position.x, s.position.y);
    window.draw(smoke_shape);
  }
  for (const auto &r : rockets) {
    rocket_shape.setPosition(r.position);
    window.draw(rocket_shape);
  }
}
