/**
 * @file Button.hpp
 * @brief UI-компонент кнопки для SFML 3.0
 */
#pragma once
#include <SFML/Graphics.hpp>
#include <string>

namespace ui {
    class Button {
        private:
            sf::RectangleShape shape{};
            sf::Text label{};
            sf::Color normalColour;
            sf::Color hoverColour;  
        public:
            
    };
}