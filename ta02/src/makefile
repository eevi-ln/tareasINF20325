CXX= g++
CPPFLAGS= -Wall -Wextra -std=c++11

all: main.cpp Pila.o Cola.o ABB.o AVL.o Juego.o Tipo.hpp
	$(CXX) $^ -o $(CPPFLAGS) $@

Pila: Pila.cpp Pila.hpp
	$(CXX) $(CPPFLAGS) -c $^

Cola: Cola.cpp Cola.hpp
	$(CXX) $(CPPFLAGS) -c $^

ABB: ABB.cpp ABB.hpp
	$(CXX) $(CPPFLAGS) -c $^

AVL: AVL.cpp AVL.hpp
	$(CXX) $(CPPFLAGS) -c $^

Juego: Juego.cpp Juego.hpp
	$(CXX) $(CPPFLAGS) -c $^

.PHONY: clean
clean:
	rm -f *.o *.swp *.pch *.out *.swp main tarea1 *.gch restaurado.txt vgcore*
