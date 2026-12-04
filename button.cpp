/**
 * @file Button.cpp
 * @brief Реализация UI-компонента кнопки для SFML 3.0
 */

 #include "button.hpp"
 namespace ui {

    Button::Button(const sf::Font& font, 
                   const std::string& text, 
                   sf::Vector2f position, 
                   sf::Vector2f size, 
                   sf::Color baseColor, 
                   sf::Color hoverColor) : shape(size), label(font, text, 24), normalColor(baseColor), hoverColor(hoverColor) {
        label.setFillColor(sf::Color::Black);
        shape.setOrigin(size / 2.f);
        shape.setPosition(position);
        shape.setFillColor(normalColor);

    }
    
    void Button::update(sf::Vector2f mousePos) {

    }
    
    bool Button::isClicked(sf::Vector2f clickPos) const {

    }
    
    void Button::draw(sf::RenderWindow& window) const {

    }
    
    void Button::setText(const std::string& text) {

    }
    
    std::string Button::getText() const {

    }
 }
