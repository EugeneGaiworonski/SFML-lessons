/**
 * @file button.cpp
 * @brief Реализация UI-компонента кнопки для SFML 3.0
 */

 #include "button.hpp"
 namespace ui {

    Button::Button(const sf::Font& font, 
                   const std::string& text, 
                   sf::Vector2f position, 
                   sf::Vector2f size, 
                   sf::Color baseColor, 
                   sf::Color hoverColor) : shape(size), label(font, text, fontSize), normalColor(baseColor), hoverColor(hoverColor) {
        label.setFillColor(sf::Color::Black);
        shape.setOrigin(size / 2.f);
        shape.setPosition(position);
        shape.setFillColor(normalColor);
        setText(text);
    }
    
    void Button::update(sf::Vector2f mousePos) {
      if (shape.getGlobalBounds().contains(mousePos)) shape.setFillColor(hoverColor);
      else shape.setFillColor(normalColor);
    }
    
    bool Button::isClicked(sf::Vector2f clickPos) const {
      return shape.getGlobalBounds().contains(clickPos);
    }
    
    void Button::draw(sf::RenderWindow& window) const {
      window.draw(shape);
      window.draw(label);
    }
    
    void Button::setText(const std::string& text) {
      if (text.empty()) return;
      label.setString(text);
      sf::FloatRect bounds = label.getLocalBounds();
      label.setOrigin({ bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f });
      label.setPosition(shape.getPosition());
    }
    
    std::string Button::getText() const {
      return label.getString().toAnsiString();
    }
 }
