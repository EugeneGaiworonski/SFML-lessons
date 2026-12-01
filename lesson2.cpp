/** ## 
 * @file lesson2.cpp
 * @brief Урок 2. Примитивы и система координат
 */

#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow win (sf::VideoMode({800,600}), L"COMPOSITION", sf::Style::Default);
    win.setFramerateLimit(60);
    
    //Начальная сцена 
        sf::RectangleShape shape1({130,560}); 
        shape1.setPosition({285,17});   
        shape1.setFillColor(sf::Color(62,64,149));            

        sf::RectangleShape shape2({187,368});
        shape2.setPosition({375,94});
        shape2.setFillColor(sf::Color(145,216,247));

        sf::RectangleShape shape3({50,50});
        shape3.setPosition({390,68});
        shape3.setFillColor(sf::Color(250,50,50));
        
        sf::RectangleShape shape4({80,80});
        shape4.setPosition({260,390});
        shape4.setFillColor(sf::Color::Red);

        sf::RectangleShape shape5({340,15});
        shape5.setPosition({270,200});
        shape5.setFillColor(sf::Color::Black);

        sf::RectangleShape shape6({380,15});
        shape6.setPosition({230,240});
        shape6.setFillColor(sf::Color::Black);

        sf::RectangleShape shape7({420,15});
        shape7.setPosition({190,280});
        shape7.setFillColor(sf::Color::Black);

        sf::RectangleShape shape8({460,15});
        shape8.setPosition({150,320});
        shape8.setFillColor(sf::Color::Black);

        sf::CircleShape shape9({100});
        shape9.setOrigin({100,100});
        shape9.setPosition({430,277});
        shape9.setFillColor(sf::Color::White);

    while (win.isOpen()) {    
        while (std::optional event = win.pollEvent()) {
            if (event->is<sf::Event::Closed>()) win.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())  { 
                if (key->code == sf::Keyboard::Key::Escape) win.close();
            }
        }
        win.clear(sf::Color(225,225,255)); 
        win.draw(shape1);
        win.draw(shape2);
        win.draw(shape3);       
        win.draw(shape4);
        win.draw(shape5);
        win.draw(shape6);
        win.draw(shape7);
        win.draw(shape8);
        win.draw(shape9);
        win.display();
    }
    return (0);
}