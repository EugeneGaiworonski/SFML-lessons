/** ## 
 * @file lesson3.cpp
 * @brief Урок 3. Время и плавное движение (Delta Time)
 */

#include <SFML/Graphics.hpp>

int main () {
    sf::RenderWindow win (sf::VideoMode({800,600}), L"ARCANOID", sf::Style::Default);
    win.setFramerateLimit(60);
    sf::Clock clock;
    float dt {0};
    sf::Vector2f velocity {250.f, 180.f};
    sf::Vector2f coord {0.f,0.f};
    sf::CircleShape ball({30.f});
    ball.setOrigin({30.f,30.f});
    ball.setPosition({400.f,300.f});


    // Основной цикл
    while (win.isOpen()) {
        dt = clock.restart().asSeconds();
        // Обработка событий окна
        while (std::optional event = win.pollEvent()) {
            if (event->is<sf::Event::Closed>()) win.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())  { 
                if (key->code == sf::Keyboard::Key::Escape) win.close();
            }
        }
        // Отрисовка - обязательна
        win.clear(sf::Color::Black); //amber
        ball.move(velocity * dt);
        
        coord = ball.getPosition();
        if ((coord.x <= 30.f) || (coord.x >= 770.f)) velocity.x = -velocity.x;
        if ((coord.y <= 30.f) || (coord.y >= 570.f)) velocity.y = -velocity.y;
        win.draw(ball);
        win.display();
    }
    return 0;
}