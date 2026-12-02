/** ## 
 * @file lesson5\6.cpp
 * @brief Урок 6. Шрифты и работа с текстом
 */

 #include "SFML/Graphics.hpp"
#include <array>

constexpr size_t SCREEN_WIDTH = 800;
constexpr size_t SCREEN_HEIGTH = 600; 

 int main () {
    sf::RenderWindow mainWin(sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGTH}), L"YES, WE COUNT!");
    mainWin.setFramerateLimit(60);
    
    return 0;
 }