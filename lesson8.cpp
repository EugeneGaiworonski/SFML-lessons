/** ## 
 * @file lesson8.cpp
 * @brief Своя структура «Кнопка» 
 */

#include <cmath> 
#include <SFML/Graphics.hpp>
#include "button.hpp"

constexpr size_t SCREEN_WIDTH = 800;
constexpr size_t SCREEN_HEIGTH = 600;

constexpr float btnSize = 100.f;
constexpr float gap = 20.f;
constexpr float startX = 160.f; // Центр 1-й кнопки: (800 - (5*100 + 4*20)) / 2 + 50


int main() {
    sf::RenderWindow win(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGTH}),L"PUSH BUTTON.");
    win.setFramerateLimit(60);
    
#ifdef _WIN32
    const std::string fontPath = "C:/Windows/Fonts/arial.ttf";
#else
    const std::string fontPath = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
#endif
    sf::Font font;
    if (!font.openFromFile(fontPath)) return -1;
    std::vector<ui::Button> buttons; 

    for (size_t i = 0; i < 5; ++i) buttons.emplace_back(font, std::to_string(i), sf::Vector2f{ startX + i * (btnSize + gap), SCREEN_HEIGTH / 2.f }, sf::Vector2f{ btnSize, btnSize });

    sf::Text statusText(font, "Click any button", 32);
    auto centerStatus = [&]() {
      sf::FloatRect bounds = statusText.getLocalBounds();
      statusText.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                            bounds.position.y + bounds.size.y / 2.f });
      statusText.setPosition({ SCREEN_WIDTH / 2.f, 120.f });
      };
    centerStatus(); // Центрируем начальную строку "Click any button"


    while (win.isOpen()) {
        while (const std::optional event = win.pollEvent()) { // пока есть сообщения
            if (event->is<sf::Event::Closed>()) win.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) win.close();   
            }
            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
              if (mouseBtn->button == sf::Mouse::Button::Left) {
                sf::Vector2f clickPos(mouseBtn->position);
                for (const auto& btn : buttons) {
                  if (btn.isClicked(clickPos)) {
                    statusText.setString("Pressed: " + btn.getText());
                    centerStatus();
                  }
                }
              }
            }
        }
        win.clear(sf::Color::Black);
        sf::Vector2f mousePos(sf::Mouse::getPosition(win));
        for (auto& btn : buttons) {
          btn.update(mousePos);
        }
        win.draw(statusText);
        for (const auto& btn : buttons) btn.draw(win);
        win.display();
    }
    return 0;
}