#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Color.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Event.hpp"
#include "SFML/Window/VideoMode.hpp"
#include "SFML/Window/Window.hpp"
#include <chrono>
#include <iostream>

#include <SFML/Graphics.hpp>

#include "include/World.hpp"

int main(int argc, char **argv) {

  sf::RenderWindow Window(sf::VideoMode({1920, 1080}), "Hello SFML");
  Window.setFramerateLimit(60);
  World w(Window);
  w.initWorld();

  std::chrono::high_resolution_clock::time_point start;
  std::chrono::high_resolution_clock::time_point end;
  while (Window.isOpen()) {
    while (const std::optional event = Window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        Window.close();
      }
    }

    start = std::chrono::high_resolution_clock::now();
    w.updateWorld();
    end = std::chrono::high_resolution_clock::now();
    auto ticks_to_process =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::println("Time to process world... {}", ticks_to_process);
    Window.clear();
    w.renderWorld();
    Window.display();
  }
  return 0;
}
