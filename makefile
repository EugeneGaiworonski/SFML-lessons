CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

# По умолчанию собираем финальный калькулятор (lesson10)
TARGET   ?= lesson10

# Общие модули (все .cpp в папке, кроме самих уроков lesson*.cpp)
MODULES  = $(filter-out lesson%.cpp, $(wildcard *.cpp))
HEADERS  = $(wildcard *.hpp)

all: $(TARGET)

$(TARGET): $(TARGET).cpp $(MODULES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TARGET).cpp $(MODULES) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f lesson1 lesson2 lesson3 lesson4 lesson5 lesson6 lesson7 lesson8 lesson9 lesson10 *.o

.PHONY: all run clean
