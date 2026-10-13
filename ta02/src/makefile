CXX = g++
CPPFLAGS = -Wall -Wextra -std=c++11

all: main.cpp Pila.o Cola.o ABB.o AVL.o Juego.o Tipos.o
	$(CXX) $(CPPFLAGS) $^ -o tarea2

pruebas: zpruebas.cpp Pila.o Cola.o ABB.o AVL.o Juego.o Tipos.o
	$(CXX) $(CPPFLAGS) $^ -o tarea2

Pila.o: Pila.cpp Pila.hpp
	$(CXX) $(CPPFLAGS) -c $< -o $@

Cola.o: Cola.cpp Cola.hpp
	$(CXX) $(CPPFLAGS) -c $< -o $@

ABB.o: ABB.cpp ABB.hpp
	$(CXX) $(CPPFLAGS) -c $< -o $@

AVL.o: AVL.cpp AVL.hpp
	$(CXX) $(CPPFLAGS) -c $< -o $@

Juego.o: Juego.cpp Juego.hpp
	$(CXX) $(CPPFLAGS) -c $< -o $@

Tipos.o: Tipos.cpp Tipos.hpp
	$(CXX) $(CPPFLAGS) -c $< -o $@


.PHONY: clean
clean:
	rm -f *.o *.swp *.pch *.out *.swp main tarea1 *.gch restaurado.txt vgcore*
