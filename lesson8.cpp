/** ## 
 * @file lesson8.cpp
 * @brief Своя структура «Кнопка» 
 */

#include <cmath> 
#include <SFML/Graphics.hpp>

constexpr size_t SCREEN_WIDTH = 800;
constexpr size_t SCREEN_HEIGTH = 600;


int main() {
    sf::RenderWindow win(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGTH}),L"PUSH BATTON.");
    win.setFramerateLimit(60);


    while (win.isOpen()) {
        while (const std::optional event = win.pollEvent()) { // пока есть сообщения
            if (event->is<sf::Event::Closed>()) win.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) win.close();   
            }
      
        }
        win.clear(sf::Color::Black);
        
        win.display();
    }
    return 0;
}