CXX = g++
CPPFLAGS = -Wall -Wextra -std=c++11

all: main.cpp Grafo.o Digrafo.o EstructurasAuxiliares.o Logistica.o
	$(CXX) $(CPPFLAGS) $^ -o tarea3

pruebas: pruebas.cpp Grafo.o Digrafo.o EstructurasAuxiliares.o Logistica.o
	$(CXX) $(CPPFLAGS) $^ -o tarea3

heap: pruebasHeap.cpp Grafo.o Digrafo.o EstructurasAuxiliares.o Logistica.o
	$(CXX) $(CPPFLAGS) $^ -o tarea3

Grafo.o: Grafo.cpp Grafo.hpp
	$(CXX) $(CPPFLAGS) -c $^

Digrafo.o: Digrafo.cpp Digrafo.hpp
	$(CXX) $(CPPFLAGS) -c $^

EstructurasAuxiliares.o: EstructurasAuxiliares.cpp EstructurasAuxiliares.hpp
	$(CXX) $(CPPFLAGS) -c $^

Logistica.o: Logistica.cpp Logistica.hpp
	$(CXX) $(CPPFLAGS) -c $^

.PHONY: clean

clean:
	rm -f *.o *.swp *.pch *.out *.swp tarea3 *.gch *.txt vgcore*
