/** ## 
 * @file lesson7.cpp
 * @brief 7. Текстуры и спрайты (Картинки)
 */

#include <cmath> 
#include <SFML/Graphics.hpp>

constexpr size_t SCREEN_WIDTH = 800;
constexpr size_t SCREEN_HEIGTH = 600;
constexpr float ANGLE_CORRECTION = 1.5707963f; // коррекция угла в радианах так как  картина направлена "носом" вверх

int main() {
    sf::RenderWindow win(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGTH}),L"LOST IN SPACE...");
    win.setFramerateLimit(60);

    sf::Texture bgTex, rocketTex;
    if (!bgTex.loadFromFile("spaceback.png") || !rocketTex.loadFromFile("rocket.png")) return -1;

    sf::Sprite bgSprite(bgTex);
    sf::Sprite rocketSprite(rocketTex);
    
    sf::Vector2f texCenter(rocketTex.getSize());
    rocketSprite.setOrigin(texCenter / 2.f);   
    rocketSprite.setPosition({SCREEN_WIDTH / 2.f, SCREEN_HEIGTH / 2.f});

    while (win.isOpen()) {
        while (const std::optional event = win.pollEvent()) { // пока есть сообщения
            if (event->is<sf::Event::Closed>()) win.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) win.close();   
            }
      
        }
        win.clear(sf::Color::Black);
        
        sf::Vector2f mousePos(sf::Mouse::getPosition(win));
        sf::Vector2f direction = mousePos - rocketSprite.getPosition();
        float rotationAngle = std::atan2(direction.y, direction.x);
        rocketSprite.setRotation(sf::radians(rotationAngle + ANGLE_CORRECTION));

        win.draw(bgSprite);
        win.draw(rocketSprite);
        win.display();
    }
    return 0;
}