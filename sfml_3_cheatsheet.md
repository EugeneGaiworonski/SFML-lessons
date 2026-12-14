# Конспект по SFML на C++ (Шпаргалка)
**Версия стандарта:** C++17 / SFML 3.0+

---

## Оглавление
1. [Архитектура модулей и сборка](#01-архитектура-модулей-и-сборка)
2. [Базовый игровой цикл (Game Loop)](#02-базовый-игровой-цикл-game-loop)
3. [Графика: фигуры, спрайты, текст и углы](#03-графика-фигуры-спрайты-текст-и-углы)
4. [Управление, ввод текста и Delta Time](#04-управление-ввод-текста-и-delta-time)
5. [Коллизии, мышь, границы (FloatRect) и аудио](#05-коллизии-мышь-границы-floatrect-и-аудио)
6. [Камеры и области просмотра (sf::View)](#06-камеры-и-области-просмотра-sfview)
7. [Вершинные массивы (sf::VertexArray)](#07-вершинные-массивы-sfvertexarray)

---

## 01. Архитектура модулей и сборка
SFML состоит из 5 независимых компонентов. Каждый подключается своим заголовочным файлом и требует соответствующей линковки при сборке проекта:

* **System** (`<SFML/System.hpp>`) — векторы (`Vector2f`), углы (`Angle`), часы (`Clock`), время (`Time`), потоки и строки (`sf::String`).
* **Window** (`<SFML/Window.hpp>`) — создание окна, события (`std::optional<sf::Event>`), клавиатура, мышь, геймпад, контекст OpenGL.
* **Graphics** (`<SFML/Graphics.hpp>`) — 2D-отрисовка: `RenderWindow`, текстуры, спрайты, фигуры, текст, вершины и камеры (`View`).
* **Audio** (`<SFML/Audio.hpp>`) — короткие звуковые эффекты (`SoundBuffer`/`Sound`) и потоковая музыка (`Music`).
* **Network** (`<SFML/Network.hpp>`) — сокеты TCP/UDP, пакеты (`Packet`), HTTP и FTP.

### Команда сборки в Linux / Ubuntu
*(обязателен стандарт C++17 или выше)*

```bash
g++ -std=c++17 main.cpp -o app -lsfml-graphics -lsfml-window -lsfml-system
```

---

## 02. Базовый игровой цикл (Game Loop)
Любое приложение на SFML строится вокруг трёх этапов на каждом кадре:
`[1. События]` → `[2. Обновление логики]` → `[3. Отрисовка]`

### Главные изменения SFML 3.0 в цикле
* Размеры окна передаются вектором в фигурных скобках: `sf::VideoMode({800, 600})`.
* `pollEvent()` больше не принимает аргумент, а возвращает `std::optional<sf::Event>`.
* Тип события проверяется через шаблонные методы `is<...>()` и `getIf<...>()`.

### Пример (`main.cpp`)
```cpp
#include <SFML/Graphics.hpp>

int main() {
    // 1. Создание окна 800x600 с заголовком (поддержка кириллицы через L"...")
    sf::RenderWindow window(sf::VideoMode({800, 600}), L"SFML 3.0 Game");
    window.setFramerateLimit(60); // Ограничение FPS

    // 2. Главный цикл приложения
    while (window.isOpen()) {
        
        // А. Обработка очереди событий (std::optional)
        while (const std::optional event = window.pollEvent()) {
            // Закрытие по крестику
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            // Одиночное нажатие клавиши (например, Escape)
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
        }

        // Б. Обновление логики игры (движение, физика, ИИ)
        // ...

        // В. Отрисовка (Очистка -> Рисование -> Вывод на экран)
        window.clear(sf::Color(30, 30, 40));
        // window.draw(object);
        window.display();
    }
    return 0;
}
```

---

## 03. Графика: фигуры, спрайты, текст и углы
### Важные правила SFML 3.0
1. **`sf::Texture` и `sf::Font`** — тяжёлые ресурсы. Они должны оставаться в памяти всё время, пока существуют привязанные к ним спрайты или тексты.
2. У `sf::Sprite` и `sf::Text` **больше нет** пустых конструкторов по умолчанию! Текстура и шрифт обязаны передаваться сразу при создании объекта.
3. Все координаты, размеры и масштабы передаются через векторы: `{x, y}`.
4. Углы поворота задаются строго через `sf::degrees(deg)` или `sf::radians(rad)`.

### Пример (`graphics_example.cpp`)
```cpp
// --- 1. Примитивы (Круг и Прямоугольник) ---
sf::CircleShape circle(50.f);
circle.setFillColor(sf::Color::Green);
circle.setOrigin({50.f, 50.f});       // Центр привязки и вращения
circle.setPosition({100.f, 100.f});   // Координаты через {x, y}

sf::RectangleShape box({120.f, 40.f});
box.setRotation(sf::degrees(45.f));   // В SFML 3.0 угол — это тип sf::Angle

// --- 2. Текстура и Спрайт ---
sf::Texture playerTex;
if (!playerTex.loadFromFile("assets/hero.png")) {
    // Обработка ошибки загрузки
}

sf::Sprite playerSprite(playerTex);   // Текстура передаётся сразу!
playerSprite.setPosition({300.f, 250.f});
playerSprite.setScale({2.f, 2.f});    // Масштаб вектором {sx, sy}

// --- 3. Шрифт и Текст ---
sf::Font font;
// В Ubuntu системный шрифт: "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
if (!font.openFromFile("assets/arial.ttf")) { // В SFML 3.0 openFromFile вместо loadFromFile!
    // Обработка ошибки загрузки шрифта
}

// Порядок аргументов в SFML 3.0: (шрифт, строка, размер)
sf::Text scoreText(font, "Score: 0", 24);
scoreText.setFillColor(sf::Color::White);
scoreText.setPosition({15.f, 10.f});
```

---

## 04. Управление, ввод текста и Delta Time
Для плавного движения используйте опрос клавиш в реальном времени вне цикла событий (`sf::Keyboard::isKeyPressed`) и умножайте скорость на время кадра (`dt`).

Коды клавиш и кнопок мыши в SFML 3.0 являются строго типизированными `enum class`:
* **Клавиатура:** `sf::Keyboard::Key::W`, `Space`, `Enter`, `Escape`, `Left`, `Right`...
* **Мышь:** `sf::Mouse::Button::Left`, `Right`, `Middle`.

### Пример (`movement_and_input.cpp`)
```cpp
sf::Clock clock;
float speed = 250.f; // пикселей в секунду

while (window.isOpen()) {
    // 1. Вычисляем время, прошедшее с прошлого кадра
    float dt = clock.restart().asSeconds();

    // 2. События (разовые клики и ввод символов с клавиатуры)
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) window.close();

        // Ввод печатных символов (для полей ввода и калькулятора)
        if (const auto* text = event->getIf<sf::Event::TextEntered>()) {
            char32_t unicode = text->unicode; // Код символа (например, '0'..'9', 8 = Backspace)
        }
    }

    // 3. Плавное движение (опрос состояния клавиш)
    sf::Vector2f movement({0.f, 0.f});

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) movement.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) movement.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) movement.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) movement.x += 1.f;

    // Применяем перемещение с учётом Delta Time
    playerSprite.move(movement * speed * dt);
}
```

---

## 05. Коллизии, мышь, границы (FloatRect) и аудио
### 1. Новая структура прямоугольника `sf::FloatRect` в SFML 3.0
Вместо старых полей `.left`, `.top`, `.width`, `.height` теперь используются два вектора:

```cpp
sf::FloatRect bounds = obj.getGlobalBounds();
```
* **Левый верхний угол:** `bounds.position.x`, `bounds.position.y`
* **Ширина и высота:** `bounds.size.x`, `bounds.size.y`

### 2. Столкновение двух объектов (AABB)
В SFML 3.0 метод `intersects()` заменён на `findIntersection()`:

```cpp
if (const std::optional intersection = obj1.getGlobalBounds().findIntersection(obj2.getGlobalBounds())) {
    // Столкновение произошло! intersection содержит область пересечения (sf::FloatRect)
}
```

### 3. Проверка клика/наведения мыши на объект (кнопку)
```cpp
// getPosition(window) возвращает sf::Vector2i, приводим к sf::Vector2f:
sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));
if (buttonShape.getGlobalBounds().contains(mousePos)) {
    // Курсор находится внутри кнопки
}
```

### 4. Короткие звуковые эффекты (выстрелы, клики)
```cpp
sf::SoundBuffer buffer("click.wav"); // Можно загружать прямо в конструкторе
sf::Sound sound(buffer);             // В SFML 3.0 буфер передаётся в конструктор!
sound.play();
```

### 5. Фоновая музыка
*(стримится с диска частями, не забивая ОЗУ)*

```cpp
sf::Music music;
if (music.openFromFile("music.ogg")) {
    music.setLooping(true); // В SFML 3.0 setLooping() вместо setLoop()!
    music.play();
}
```

---

## 06. Камеры и области просмотра (sf::View)
Класс `sf::View` работает как 2D-камера: позволяет перемещаться по большому игровому миру, приближать/отдалять сцену (зум), вращать экран и делать мини-карты или split-screen.

### Основные методы
* `sf::View view(center, size)` или `sf::View view(FloatRect)` — создание камеры по центру и размеру видимой области либо по прямоугольнику.
* `view.setCenter({x, y})` / `view.move({dx, dy})` — перемещение центра камеры (например, слежение за игроком).
* `view.setSize({w, h})` / `view.zoom(factor)` — изменение масштаба (`0.5f` приближает в 2 раза, `2.0f` отдаляет в 2 раза).
* `view.setRotation(sf::degrees(deg))` — поворот камеры.
* `view.setViewport(FloatRect({left, top}, {width, height}))` — задаёт долю окна (от `0.f` до `1.f`), куда выводится камера (удобно для мини-карты или разделения экрана).
* `window.setView(view)` — активация камеры (копирует состояние `view` в окно). Для отрисовки интерфейса (HUD) поверх камеры возвращайте стандартный вид: `window.setView(window.getDefaultView())`.

### Перевод координат экрана в координаты мира
Когда камера сдвинута или масштабирована, пиксельные координаты мыши не совпадают с координатами игрового мира. Для перевода используется `mapPixelToCoords`:

```cpp
sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos, cameraView);
```

### Пример (`camera_example.cpp`)
```cpp
// Создаём камеру размером 800x600 с центром в точке (400, 300)
sf::View camera({400.f, 300.f}, {800.f, 600.f});

// В игровом цикле:
camera.setCenter(playerSprite.getPosition()); // Камера следует за игроком
window.setView(camera);
// window.draw(worldMap);
// window.draw(playerSprite);

// Возвращаем камеру по умолчанию для отрисовки неподвижного UI (очки, кнопки)
window.setView(window.getDefaultView());
// window.draw(scoreText);
```

---

## 07. Вершинные массивы (sf::VertexArray)
`sf::VertexArray` — низкоуровневый инструмент для быстрой отрисовки тысяч примитивов (тайловых карт, систем частиц, сложных полигонов) за **один вызов** `window.draw()`, что сильно экономит ресурсы GPU.

### Устройство вершины (`sf::Vertex`) и примитивы (`sf::PrimitiveType`)
Каждая вершина `sf::Vertex` содержит три поля:
1. `position` (`sf::Vector2f`) — координаты вершины.
2. `color` (`sf::Color`) — цвет вершины (автоматически интерполируется между вершинами в градиент).
3. `texCoords` (`sf::Vector2f`) — координаты на текстуре в пикселях.

В SFML 3.0 типы примитивов передаются через строго типизированный `enum class sf::PrimitiveType`:
* `Points` — набор отдельных точек.
* `Lines` — пары вершин образуют отдельные отрезки.
* `LineStrip` — ломаная линия (каждая следующая вершина соединяется с предыдущей).
* `Triangles` — каждые 3 вершины образуют независимый треугольник (в SFML 3.0 тип `Quads` удалён, прямоугольники строятся из двух треугольников — 6 вершин).
* `TriangleStrip` — лента связанных треугольников.
* `TriangleFan` — веер треугольников с общей первой вершиной.

### Пример (`vertex_array_example.cpp`)
```cpp
// Создаём массив из 3 вершин для отрисовки градиентного треугольника
sf::VertexArray triangle(sf::PrimitiveType::Triangles, 3);

triangle[0].position = {400.f, 100.f};
triangle[0].color = sf::Color::Red;

triangle[1].position = {600.f, 450.f};
triangle[1].color = sf::Color::Green;

triangle[2].position = {200.f, 450.f};
triangle[2].color = sf::Color::Blue;

// В цикле отрисовки (если нужна текстура: window.draw(triangle, &texture)):
window.draw(triangle);
```
