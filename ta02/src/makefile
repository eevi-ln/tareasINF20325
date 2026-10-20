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
	diff ../testCases/suiteA/salida_A_esperada.txt ../testCases/suiteA/salidaAReal.txt

compB: runB
	diff ../testCases/suiteB/salida_B_esperada.txt ../testCases/suiteB/salidaBReal.txt

compC: runC
	diff ../testCases/suiteC/salida_C_esperada.txt ../testCases/suiteC/salidaCReal.txt

compD: runD
	diff ../testCases/suiteD/salida_D_esperada.txt ../testCases/suiteD/salidaDReal.txt

compE: runE
	diff ../testCases/suiteE/salida_E_esperada.txt ../testCases/suiteE/salidaEReal.txt

compF: runF
	diff ../testCases/suiteF/salida_F_esperada.txt ../testCases/suiteF/salidaFReal.txt
