CXX = g++
CPPFLAGS = -Wall -Wextra -std=c++11
ARCHIVOS = 1 2 3 4 5 6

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

.PHONY: clean run1 run2 run3 run4 run5 val1 val2 val3 val4 val5

clean:
	rm -f *.o *.swp *.pch *.out *.swp tarea3 *.gch *.txt vgcore*
	rm -f ../testCases/test[1-6]/salida*.txt

run1: all
	./tarea3 < ../testCases/test1/test1.txt

run2: all
	./tarea3 < ../testCases/test2/test2.txt

run3: all
	./tarea3 < ../testCases/test3/test3.txt

run4: all
	./tarea3 < ../testCases/test4/test4.txt

run5: all
	./tarea3 < ../testCases/test5/test5.txt

run6: all
	./tarea3 < ../testCases/test6/test6.txt

run: all
	for i in $(ARCHIVOS); do \
		./tarea3 < ../testCases/test$$i/test$$i.txt; \
	done

val1: all
	valgrind -s --leak-check=full --show-leak-kinds=all ./tarea3 < ../testCases/test1/test1.txt

val2: all
	valgrind -s --leak-check=full --show-leak-kinds=all ./tarea3 < ../testCases/test2/test2.txt

val3: all
	valgrind -s --leak-check=full --show-leak-kinds=all ./tarea3 < ../testCases/test3/test3.txt

val4: all
	valgrind -s --leak-check=full --show-leak-kinds=all ./tarea3 < ../testCases/test4/test4.txt

val5: all
	valgrind -s --leak-check=full --show-leak-kinds=all ./tarea3 < ../testCases/test5/test5.txt

val6: all
	valgrind -s --leak-check=full --show-leak-kinds=all ./tarea3 < ../testCases/test6/test6.txt

val: all
	for i in $(ARCHIVOS); do \
		valgrind -s --leak-check=full --show-leak-kinds=all ./tarea3 < ../testCases/test$$i/test$$i.txt; \
	done

