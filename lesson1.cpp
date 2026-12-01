/** ## 
 * @file lesson1.cpp
 * @brief Урок 1. Окно и главный цикл (Game Loop) 
 */

#include <SFML/Graphics.hpp>

int main() {
    // Создать окно 
    sf::RenderWindow win (sf::VideoMode({800,600}), L"RUN WINDOW", sf::Style::Default);
    win.setFramerateLimit(60);
    // Основной цикл
    while (win.isOpen()) {
        // Обработка событий окна
        while (std::optional event = win.pollEvent()) {
            if (event->is<sf::Event::Closed>()) win.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())  { 
                if (key->code == sf::Keyboard::Key::Escape) win.close();
            }
        }
        // Отрисовка - обязательна
        win.clear(sf::Color(255,191,0)); //amber
        // здесь наш код win.draw...
        win.display();
    } 
    return 0;
}
