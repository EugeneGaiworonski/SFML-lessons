/** ## 
 * @file lesson5.cpp
 * @brief 5. Работа с мышью и попадание в область (Hitbox)
 */

/* **Задача:** Нарисовать 3 квадрата. При наведении курсора квадрат должен менять цвет (hover-эффект), 
а при клике левой кнопкой мыши — увеличиваться в размере */

#include "SFML/Graphics.hpp"
#include <array>

constexpr size_t SCREEN_WIDTH = 800;
constexpr size_t SCREEN_HEIGTH = 600; 

class RectangleShapeColored : public sf::RectangleShape {
    private:
        sf::Color fillColor;
    public:        
        RectangleShapeColored(sf::Vector2f size = {30.f, 30.f},
                              sf::Vector2f position = {0.f, 0.f},
                              sf::Color color = sf::Color::Cyan) : sf::RectangleShape(size), fillColor(color) {
                setOrigin({size.x / 2.f, size.y / 2.f}); 
                setPosition(position);
                setFillColor(fillColor);
            }
        
        void setColor(sf::Color color) {
            fillColor = color;
            setFillColor(fillColor);
        }

        sf::Color getColor() const {
            return fillColor;
        }
};


int main() {
    std::array<RectangleShapeColored, 3> forms = {
        RectangleShapeColored({30.f, 30.f}, {200.f, 300.f}, sf::Color::Cyan),
        RectangleShapeColored({40.f, 40.f}, {400.f, 300.f}, sf::Color::Magenta),
        RectangleShapeColored({50.f, 50.f}, {600.f, 300.f}, sf::Color::White)
    }; 
    sf::RenderWindow win(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGTH}),L"CLICK ME!");
    win.setFramerateLimit(60);

    while(win.isOpen()) {
        while (const std::optional event = win.pollEvent()) {
            if (event->is<sf::Event::Closed>()) win.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) win.close();
            }
            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) 
                if (mouseBtn->button == sf::Mouse::Button::Left) {
                    sf::Vector2f clickPos(mouseBtn->position);
                    for (auto& form : forms) {
                        if (form.getGlobalBounds().contains(clickPos)) form.setScale({1.2f, 1.2f});
                        else form.setScale({1.f,1.f});
                    }
                }
        }    
        
        win.clear(sf::Color::Black);

        sf::Vector2i intMousePos = sf::Mouse::getPosition(win);
        sf::Vector2f mousePos(intMousePos); 
        for (auto& form : forms) {
            if (form.getGlobalBounds().contains(mousePos)) form.setFillColor(sf::Color::Red);
            else form.setFillColor(form.getColor());
        } 
        
        for (const auto& form : forms) 
            win.draw(form);        
        win.display();
    }
    return 0;
}