/** ## 
 * @file lesson6.cpp
 * @brief Урок 6. Шрифты и работа с текстом
 */

#include <string>
#include <array>
#include "SFML/Graphics.hpp"

constexpr size_t SCREEN_WIDTH = 800;
constexpr size_t SCREEN_HEIGTH = 600; 

int main () {
  sf::RenderWindow mainWin(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGTH}), L"YES, WE COUNT!");
  mainWin.setFramerateLimit(60);
  int count{0};
  
  sf::Font font; 
  if (!font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) return -1;
  sf::Text label(font,"0",64);
  label.setFillColor(sf::Color::White);

  auto centerLabel = [&] () {
    sf::FloatRect bd = label.getLocalBounds();
    label.setOrigin({bd.position.x + bd.size.x / 2.f, bd.position.y + bd.size.y / 2.f});
    label.setPosition({SCREEN_WIDTH / 2.f, SCREEN_HEIGTH / 2.f});
  };
  
  centerLabel();
  while ( mainWin.isOpen()) { // пока окно открыто
    while (const std::optional event = mainWin.pollEvent()) { // пока есть сообщения
      if (event->is<sf::Event::Closed>()) mainWin.close();
      if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
          if (key->code == sf::Keyboard::Key::Escape) mainWin.close();   
      }
      if (const auto* button = event->getIf<sf::Event::MouseButtonPressed>()) {
        if (button->button == sf::Mouse::Button::Left) ++count;
        if (button->button == sf::Mouse::Button::Right) count = 0;
      }
    }
  label.setString(std::to_string(count));
  centerLabel();
  mainWin.clear(sf::Color::Black);
  mainWin.draw(label);
  mainWin.display();
  }
  return 0;
 }