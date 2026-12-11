/** 
 * @file lesson10.cpp
 * @brief Калькулятор
 */

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "button.hpp"
#include "calc.hpp"

int main() {
	// Подготовка окна, шрифта и дисплея
	sf::RenderWindow win(sf::VideoMode({ 440,520 }), L"CALCULATOR", sf::Style::Titlebar);
	win.setFramerateLimit(60);
#ifdef _WIN32
	const std::string fontPath = "C:/Windows/Fonts/arial.ttf";
#else
	const std::string fontPath = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
#endif
	sf::Font font;
	if (!font.openFromFile(fontPath)) return -1;
	// Дисплей
	sf::RectangleShape displayBox({ 400.f, 80.f }); 
	displayBox.setPosition({ 20.f, 20.f });
	displayBox.setFillColor(sf::Color(40, 40, 48));
	sf::Text displayText(font, "0", 42);
	
	
	// Клавиши
	std::vector<std::vector<std::string>> layout = {
		{ "C", "<-", "+/-",  "/" },   // Резерв для "+/-" и "/"
		{ "7", "8",  "9", "*" },   // Резерв  "*"
		{ "4", "5",  "6", "-" },   // Резерв "-"
		{ "1", "2",  "3", "+" },   // Резерв "+"
		{ "0", ".",  "",  "=" }    // Резерв "="
	};
	// Константы для отрисовки кнопок
	constexpr float btnW = 91.f;
	constexpr float btnH = 66.f;
	constexpr float gap = 12.f;
	constexpr float startX = 65.5f;
	constexpr float startY = 153.f;
	std::vector<ui::Button> buttons; 
	for (size_t row = 0; row < layout.size(); ++row) {
		for (size_t col = 0; col < layout[row].size(); ++col) {
			buttons.emplace_back(
				font,
				layout[row][col],
				sf::Vector2f{ startX + col * (btnW + gap), startY + row * (btnH + gap) },
				sf::Vector2f{ btnW, btnH }
			);
		}
	}

	// Калькулятор
	calc::Calc calc; 

	auto updateDisplay = [&]() {
		displayText.setString(calc.getDisplayText());
		auto bounds = displayText.getLocalBounds();
		displayText.setOrigin({ bounds.position.x + bounds.size.x, bounds.position.y + bounds.size.y / 2.f });
		displayText.setPosition({ 405.f, 60.f });
	};
	
	

	


	updateDisplay();

	while (win.isOpen()) {
		while (std::optional event = win.pollEvent()) {
			if (event->is<sf::Event::Closed>()) win.close();
			if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
				if (key->code == sf::Keyboard::Key::Escape) win.close();
				if (key->code == sf::Keyboard::Key::Delete) calc.clearAll();
				if (key->code == sf::Keyboard::Key::Tab) { // кнопка "+/-"
					calc.toggleSign();
					updateDisplay();
				}
				if (key->code == sf::Keyboard::Key::Enter) calc.calculate();
				
				updateDisplay();
			}
			// Обрабатываем мышь
			if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (mouseBtn->button == sf::Mouse::Button::Left) {
					sf::Vector2f clickPos(mouseBtn->position);
					for (const auto& btn : buttons) {
						if (btn.isClicked(clickPos)) {
							std::string txt = btn.getText();
							if (!txt.empty()) {
								if (txt == "C") calc.clearAll();
								if (txt == "<-") calc.backspace();
								if (txt == "+/-") calc.toggleSign();
								if (txt == "=") calc.calculate();
								if ((txt == "+") || (txt == "-") || (txt == "*") || (txt == "/")) calc.selectOperation(txt.at(0));
								if (((txt.at(0) >= '0') && (txt.at(0) <= '9')) || txt.at(0) == '.') calc.inputSymbol(txt.at(0));
							}
						}
					}
				}
				updateDisplay();
			}
			// ... и клавитуру
			if (const auto* textEv = event->getIf<sf::Event::TextEntered>()) {
				char32_t code = textEv->unicode;
				if (code == 8) calc.backspace();
				else if ((code >= '0' && code <= '9') || code == '.')
					calc.inputSymbol(static_cast<char>(code));
				else if (code == 'C' || code == 'c') calc.clearAll();
				else if (code == '+' || code == '-' || code == '*' || code == '/') {
					calc.selectOperation(static_cast<char>(code));
				}
				else if (code == '=') calc.calculate();
				updateDisplay();
			}
		}
		// Здесь обновляем наведение мыши у кнопок
		sf::Vector2f mousePos(sf::Mouse::getPosition(win));
		for (auto& btn : buttons) btn.update(mousePos);

		win.clear(sf::Color::Black);
		//updateDisplay();
		win.draw(displayBox);
		win.draw(displayText);
		
		for (const auto& btn : buttons) btn.draw(win);
		win.display();
	}
	return 0;
}