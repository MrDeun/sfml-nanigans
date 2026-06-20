#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Color.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Event.hpp"
#include "SFML/Window/VideoMode.hpp"
#include "SFML/Window/Window.hpp"
#include <iostream>

#include <SFML/Graphics.hpp>

#include "include/World.hpp"

int main(int argc, char **argv) {

  sf::RenderWindow Window(sf::VideoMode({800, 600}), "Hello SFML");
  Window.setFramerateLimit(60);
  World w(Window);
  w.initWorld();

  while (Window.isOpen()) {
    while (const std::optional event = Window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        Window.close();
      }
    }

    w.updateWorld();
    Window.clear();
    w.renderWorld();
    Window.display();
  }
  return 0;
}
