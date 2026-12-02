/** ## 
 * @file lesson4.cpp
 * @brief Урок 4. Управление с клавиатуры: События vs Опрос
 */

#include <SFML/Graphics.hpp>
#include <random>
#include <array>

constexpr size_t SCREEN_WIDTH = 800;
constexpr size_t SCREEN_HEIGTH = 600;
constexpr float FORM_SIZE = 30.f; 
sf::Clock cclock;

sf::Color selectColor(sf::Color currentColor); 
sf::Vector2f WASD(sf::Vector2f currentPos, float dt);


int main() {
    sf::Color fillColor{sf::Color::Cyan};

    sf::RenderWindow myWin(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGTH}), L"MOVE IT!");
    myWin.setFramerateLimit(60);

    sf::RectangleShape form({FORM_SIZE, FORM_SIZE});
    form.setOrigin({FORM_SIZE / 2.f,FORM_SIZE / 2.f});
    form.setPosition({SCREEN_WIDTH / 2, SCREEN_HEIGTH / 2});

    while(myWin.isOpen()) {
        float dt = cclock.restart().asSeconds(); 
        while (const std::optional myEv = myWin.pollEvent()) {
            if (myEv->is<sf::Event::Closed>()) myWin.close();
            if (const auto* myKey = myEv->getIf<sf::Event::KeyPressed>()) {
                if (myKey->code == sf::Keyboard::Key::Escape) myWin.close();
                if (myKey->code == sf::Keyboard::Key::Space) fillColor = selectColor(fillColor);
            }
        }
        myWin.clear(sf::Color::Black);
        form.setFillColor(fillColor);
        
        form.move(WASD(form.getPosition(),  dt));
        myWin.draw(form);
        myWin.display();
    }
    return 0;
}

sf::Color selectColor(sf::Color currentColor) {
    std::random_device dice;
    std::mt19937 gen(dice());
    std::uniform_int_distribution<int> dist(0,2);
    static constexpr std::array<sf::Color, 3> colors = {
        sf::Color::Cyan,
        sf::Color::Magenta,
        sf::Color::White
    };
    sf::Color value;

    do {
        value = colors[dist(gen)];
    } while (value == currentColor);
    return value;
}

sf::Vector2f WASD(sf::Vector2f currentPos, float dt) {
    constexpr float speed = 300.f; // пикселей за кадр (при 60 FPS = 300 пикс/сек)
    constexpr float halfSize = FORM_SIZE / 2.f;
    sf::Vector2f offset{0.f, 0.f};

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) offset.y -= (speed * dt);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) offset.y += (speed * dt);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) offset.x -= (speed * dt);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) offset.x += (speed * dt);
    
    if ((currentPos.x + offset.x < halfSize) || (currentPos.x + offset.x > SCREEN_WIDTH - halfSize)) offset.x = 0.f;
    if ((currentPos.y + offset.y < halfSize) || (currentPos.y + offset.y > SCREEN_HEIGTH - halfSize)) offset.y = 0.f;
    
    return offset;
}