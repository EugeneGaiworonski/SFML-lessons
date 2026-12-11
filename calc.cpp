/**
 * @file calc.cpp
 * @brief Реализация класса калькулятора
 */

#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include "calc.hpp"

namespace calc {

  std::string Calc::formatResult(double value) const { // Форматирование через std::ostringstream  
    std::ostringstream buffer;

    if (value == 0.0) return "0";
    buffer << std::setprecision(10) << value;
    return buffer.str();
  }

  void Calc::inputSymbol(char ch) {      // Цифры '0'..'9' и точка '.'
    if (resetOnNextDigit || (currentText == "Error")) {
      currentText = "0";
      resetOnNextDigit = false;
    }
      // Если ch >= '0' && ch <= '9': если currentText == "0", заменяем его на std::string(1, ch), иначе дописываем currentText += ch (пока длина < 12)
      if ((ch >= '0') && (ch <= '9')) {
        if (currentText == "0") currentText = std::string(1, ch);
        else if (currentText.length() < 12) currentText += ch;
      }
      // Если ch == '.': если в строке еще нет точки (currentText.find('.') == std::string::npos), дописываем currentText += '.'
      if (ch == '.')
        if (currentText.find('.') == std::string::npos) currentText += '.';
    
  }

  void Calc::backspace() {               // Удаление последнего символа '<-'
    if (resetOnNextDigit || (currentText == "Error")) {
      clearAll();
      return;
    }
    if ((currentText.size() == 1) || ((currentText.size() == 2) && (currentText.at(0) == '-'))) {
      currentText = "0";
    }
    else {
      currentText.pop_back(); // удаляем последний символ!
    }
  }

  void Calc::clearAll() {                // Полный сброс 'C'
    currentText = "0";
    firstNum = 0.;
    currentOp = '\0';
    resetOnNextDigit = false;
  }

  void Calc::toggleSign() {              // Смена знака '+/-'
    if (currentText == "Error" || currentText == "0" || currentText == "0.") {
      return;
    }
    if (resetOnNextDigit) { // Если на экране результат прошлого вычисления, снимаем флаг сброса, чтобы пользователь мог продолжить работу с этим числом
      resetOnNextDigit = false;
    }
    if (currentText[0] == '-') {
      currentText.erase(0, 1); 
    }
    else {
      currentText.insert(0, 1, '-'); 
    }
  }
  
  void Calc::selectOperation(char op) {  // Выбор операции '+', '-', '*', '/'
    if (currentText == "Error") return;
    if ((currentOp != '\0') && (!resetOnNextDigit)) calculate();
    if (currentText != "Error") {
      std::stringstream(currentText) >> firstNum;
      currentOp = op;
      resetOnNextDigit = true;
    }
  }

  void Calc::calculate() {               // Вычисление результата '='
    if (currentOp == '\0' || currentText == "Error") return;
    double secondNum{ 0.0 };
    std::stringstream(currentText) >> secondNum;
    double result{ 0.0 };

    switch (currentOp) {
    case '+':
      result = firstNum + secondNum; 
      break;
    case '-':
      result = firstNum - secondNum;
      break;
    case '*':
      result = firstNum * secondNum;
      break;
    case '/':
      if ((std::abs(secondNum) - 0.0) <= 1e-12) {
        currentText = "Error";
        currentOp = '\0';
        resetOnNextDigit = true;
        return;
      }
      result = firstNum / secondNum;
      break;
    }

    currentText = formatResult(result);
    currentOp = '\0';
    resetOnNextDigit = true;
  }

} // namespace