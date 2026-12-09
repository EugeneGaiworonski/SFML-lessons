/** ##
 * @file lesson9.cpp
 * @brief Ввод текста и логика дисплея
 */

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "button.hpp"

int main() {
	// Подготовка окна, шрифта и дисплея
	sf::RenderWindow win(sf::VideoMode({ 440,520 }), L"INPUT-OUTPUT", sf::Style::Titlebar);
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
	std::string currentText = "0";
	// Клавиши
	std::vector<std::vector<std::string>> layout = {
		{ "C", "<-", "",  "" },   // Резерв для "+/-" и "/"
		{ "7", "8",  "9", "" },   // Резерв  "*"
		{ "4", "5",  "6", "" },   // Резерв "-"
		{ "1", "2",  "3", "" },   // Резерв "+"
		{ "0", ".",  "",  "" }    // Резерв "="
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

	auto updateDisplay = [&]() {
		displayText.setString(currentText);
		auto bounds = displayText.getLocalBounds();
		displayText.setOrigin({ bounds.position.x + bounds.size.x, bounds.position.y + bounds.size.y / 2.f });
		displayText.setPosition({ 405.f, 60.f });
	};

	auto inputSymbol = [&](char ch) {
		// Если ch >= '0' && ch <= '9': если currentText == "0", заменяем его на std::string(1, ch), иначе дописываем currentText += ch (пока длина < 12)
		if ((ch >= '0') && (ch <= '9')) {
			if (currentText == "0") currentText = std::string(1, ch); 
			else if (currentText.length() < 12) currentText += ch;
		}
		// Если ch == '.': если в строке еще нет точки (currentText.find('.') == std::string::npos), дописываем currentText += '.'
		if (ch == '.')
			if (currentText.find('.') == std::string::npos) currentText += '.';
		updateDisplay();
	};

	auto clearAll = [&]() {
		currentText = "0";
		updateDisplay();
	};

	auto backspace = [&]() {
		if (currentText.size() > 1) currentText.pop_back();
		else currentText = "0";
		updateDisplay();
	};


	updateDisplay();

	while (win.isOpen()) {
		while (std::optional event = win.pollEvent()) {
			if (event->is<sf::Event::Closed>()) win.close();
			if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
				if (key->code == sf::Keyboard::Key::Escape) win.close();
				if (key->code == sf::Keyboard::Key::Delete) clearAll();
			}
			// Обрабатываем мышь
			if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (mouseBtn->button == sf::Mouse::Button::Left) {
					sf::Vector2f clickPos(mouseBtn->position);
					for (const auto& btn : buttons) {
						if (btn.isClicked(clickPos)) {
							std::string txt = btn.getText();
							if (!txt.empty()) {
								if (txt == "C") clearAll();
								if (txt == "<-") backspace();
								if (((txt[0] >= '0') && (txt[0] <= '9')) || txt[0] == '.') inputSymbol(txt[0]);
							}
						}
					}
				}
			}
			// ... и клавитуру
			if (const auto* textEv = event->getIf<sf::Event::TextEntered>()) {
				char32_t code = textEv->unicode;
				if (code == 8) backspace();
				else if ((code >= '0' && code <= '9') || code == '.') {
					inputSymbol(static_cast<char>(code));
				}
			}
		}
		// Здесь обновляем наведение мыши у кнопок
		sf::Vector2f mousePos(sf::Mouse::getPosition(win));
		for (auto& btn : buttons) btn.update(mousePos);

		win.clear(sf::Color::Black);
		// updateDisplay();
		win.draw(displayBox);
		win.draw(displayText);
		
		for (const auto& btn : buttons) btn.draw(win);
		win.display();
	}
	return 0;
}