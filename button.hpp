/**
 * @file button.hpp
 * @brief UI-компонент кнопки для SFML 3.0
 */
#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace ui {
    constexpr sf::Color btnNormalColor = sf::Color(240,240,240);
    constexpr sf::Color btnHoverColor = sf::Color(170,170,170);
    constexpr unsigned fontSize = 48;

    class Button {
        private:
            sf::RectangleShape shape;
            sf::Text label;
            sf::Color normalColor;
            sf::Color hoverColor;  
        public:
            Button(const sf::Font& font, 
                   const std::string& text, 
                   sf::Vector2f position, 
                   sf::Vector2f size, 
                   sf::Color baseColor = sf::Color(ui::btnNormalColor), 
                   sf::Color hoverColor = sf::Color(ui::btnHoverColor));    
            void update(sf::Vector2f mousePos);
            bool isClicked(sf::Vector2f clickPos) const;
            void draw(sf::RenderWindow& window) const;
            void setText(const std::string& text);
            std::string getText() const;
    };
}

