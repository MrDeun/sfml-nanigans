#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Event.hpp"
#include "SFML/Window/Keyboard.hpp"
#include "SFML/Window/VideoMode.hpp"
#include <chrono>

#include <SFML/Graphics.hpp>
#include <iterator>
#include <numeric>
#include <print>

#include "include/World.hpp"

int main(int argc, char **argv) {

  sf::RenderWindow Window(sf::VideoMode({1920, 1080}), "Hello SFML");
  Window.setFramerateLimit(60);
  World w(Window);
  w.initWorld();

  std::chrono::high_resolution_clock::time_point start;
  std::chrono::high_resolution_clock::time_point end;
  std::vector<std::chrono::microseconds> foo;
  while (Window.isOpen()) {
    while (const std::optional event = Window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        Window.close();
      }
      if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->scancode == sf::Keyboard::Scancode::Space) {
          w.spawnNewRocket();
        }
      }
    }

    start = std::chrono::high_resolution_clock::now();
    w.updateWorld();
    end = std::chrono::high_resolution_clock::now();
    auto ticks_to_process =
        std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    foo.push_back(ticks_to_process);
    if (foo.size() == 100) {
      auto res = std::accumulate(std::begin(foo), std::end(foo),
                                 static_cast<std::chrono::microseconds>(0));
      std::println("Average time: {}", res / 100);
      foo.clear();
    }
    Window.clear();
    w.renderWorld();
    Window.display();
  }
  return 0;
}
