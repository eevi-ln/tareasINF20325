CXX = g++
CPPFLAGS = -Wall -Wextra -std=c++11

all: main.cpp Pila.o Cola.o ABB.o AVL.o Juego.o Tipos.o
	$(CXX) $(CPPFLAGS) $^ -o tarea2

pruebas: zpruebas.cpp Pila.o Cola.o ABB.o AVL.o Juego.o Tipos.o
	$(CXX) $(CPPFLAGS) $^ -o tarea2

Pila.o: Pila.cpp Pila.hpp
	$(CXX) $(CPPFLAGS) -c $^

Cola.o: Cola.cpp Cola.hpp
	$(CXX) $(CPPFLAGS) -c $^

ABB.o: ABB.cpp ABB.hpp
	$(CXX) $(CPPFLAGS) -c $^

AVL.o: AVL.cpp AVL.hpp
	$(CXX) $(CPPFLAGS) -c $^

Juego.o: Juego.cpp Juego.hpp
	$(CXX) $(CPPFLAGS) -c $^

Tipos.o: Tipos.cpp Tipos.hpp
	$(CXX) $(CPPFLAGS) -c $^

.PHONY: clean
clean:
	rm -f *.o *.swp *.pch *.out *.swp tarea2 *.gch vgcore*
