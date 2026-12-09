CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

lesson8: lesson8.cpp button.cpp button.hpp
	$(CXX) $(CXXFLAGS) lesson8.cpp button.cpp -o lesson8 $(LIBS)

run: lesson8
	./lesson8

clean:
	rm -f lesson8
