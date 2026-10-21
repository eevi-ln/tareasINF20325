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

.PHONY: clean runA runB runC runD runE runF compA compB compC compD compE compF
clean:
	rm -f *.o *.swp *.pch *.out *.swp tarea2 *.gch vgcore*

runA: all
	./tarea2 ../testCases/suiteA/inicio_A.txt ../testCases/suiteA/partida_A.txt arbol_A.txt > ../testCases/suiteA/salidaAReal.txt

runB: all
	./tarea2 ../testCases/suiteB/inicio_B.txt ../testCases/suiteB/partida_B.txt arbol_B.txt > ../testCases/suiteB/salidaBReal.txt

runC: all
	./tarea2 ../testCases/suiteC/inicio_C.txt ../testCases/suiteC/partida_C.txt arbol_C.txt > ../testCases/suiteC/salidaCReal.txt

runD: all
	./tarea2 ../testCases/suiteD/inicio_D.txt ../testCases/suiteD/partida_D.txt arbol_D.txt > ../testCases/suiteD/salidaDReal.txt

runE: all
	./tarea2 ../testCases/suiteE/inicio_E.txt ../testCases/suiteE/partida_E.txt arbol_E.txt > ../testCases/suiteE/salidaEReal.txt

runF: all
	./tarea2 ../testCases/suiteF/inicio_F.txt ../testCases/suiteF/partida_F.txt arbol_F.txt > ../testCases/suiteF/salidaFReal.txt

compA: runA
	@echo "Comparando salida (stdout):\n"
	diff -q ../testCases/suiteA/salida_A_esperada.txt ../testCases/suiteA/salidaAReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteA/arbol_A_esperado.txt arbol_A.txt

compB: runB
	@echo "Comparando salida (stdout):\n"
	diff -q ../testCases/suiteB/salida_B_esperada.txt ../testCases/suiteB/salidaBReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteB/arbol_B_esperado.txt arbol_B.txt

compC: runC
	@echo "Comparando salida (stdout):\n"
	diff -q ../testCases/suiteC/salida_C_esperada.txt ../testCases/suiteC/salidaCReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteC/arbol_C_esperado.txt arbol_C.txt

compD: runD
	@echo "Comparando salida (stdout):\n"
	diff -q ../testCases/suiteD/salida_D_esperada.txt ../testCases/suiteD/salidaDReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteD/arbol_D_esperado.txt arbol_D.txt

compE: runE
	@echo "Comparando salida (stdout):\n"
	diff -q ../testCases/suiteE/salida_E_esperada.txt ../testCases/suiteE/salidaEReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteE/arbol_E_esperado.txt arbol_E.txt

compF: runF
	@echo "Comparando salida (stdout):\n"
	diff -q ../testCases/suiteF/salida_F_esperada.txt ../testCases/suiteF/salidaFReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteF/arbol_F_esperado.txt arbol_F.txt
