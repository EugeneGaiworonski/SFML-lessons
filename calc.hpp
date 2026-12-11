/**
 * @file calc.hpp
 * @brief Класс калькулятора
 */

#pragma once
#include <string>

namespace calc {
  class Calc {
  private:
    std::string currentText = "0";
    double firstNum = 0.0;
    char currentOp = '\0';
    bool resetOnNextDigit = false;  // флаг-переключатель, который сообщает калькулятору что число на дисплее уже закончено, 
                                    // поэтому при нажатии следующей цифры экран нужно очистить, а не дописывать её в хвост

    std::string formatResult(double value) const; // Форматирование через std::ostringstream

  public:
    void inputSymbol(char ch);      // Цифры '0'..'9' и точка '.'
    void backspace();               // Удаление последнего символа '<-'
    void clearAll();                // Полный сброс 'C'
    void toggleSign();              // Смена знака '+/-'
    void selectOperation(char op);  // Выбор операции '+', '-', '*', '/'
    void calculate();               // Вычисление результата '='

    const inline std::string& getDisplayText() const { return currentText; }
  };
}