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

.PHONY: clean runA runB runC runD runE runF runLL runLR runRL runRR compA compB compC compD compE compF compLL compLR compRL compRR valA valB valC valD valE valF valLL valLR valRL valRR 
clean:
	rm -f *.o *.swp *.pch *.out *.swp tarea2 *.gch *.txt vgcore*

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

runLL: all
	./tarea2 ../testCases/suiteLL/inicio_AVL_LL.txt ../testCases/suiteLL/partida_AVL_LL.txt arbol_AVL_LL.txt > ../testCases/suiteLL/salidaAVL_LLReal.txt

runLR: all
	./tarea2 ../testCases/suiteLR/inicio_AVL_LR.txt ../testCases/suiteLR/partida_AVL_LR.txt arbol_AVL_LR.txt > ../testCases/suiteLR/salidaAVL_LRReal.txt

runRL: all
	./tarea2 ../testCases/suiteRL/inicio_AVL_RL.txt ../testCases/suiteRL/partida_AVL_RL.txt arbol_AVL_RL.txt > ../testCases/suiteRL/salidaAVL_RLReal.txt

runRR: all
	./tarea2 ../testCases/suiteRR/inicio_AVL_RR.txt ../testCases/suiteRR/partida_AVL_RR.txt arbol_AVL_RR.txt > ../testCases/suiteRR/salidaAVL_RRReal.txt


compA: runA
	@echo "A----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteA/salida_A_esperada.txt ../testCases/suiteA/salidaAReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteA/arbol_A_esperado.txt arbol_A.txt
	@echo "----------------------------------"

compB: runB
	@echo "B----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteB/salida_B_esperada.txt ../testCases/suiteB/salidaBReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteB/arbol_B_esperado.txt arbol_B.txt
	@echo "----------------------------------"

compC: runC
	@echo "C----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteC/salida_C_esperada.txt ../testCases/suiteC/salidaCReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteC/arbol_C_esperado.txt arbol_C.txt
	@echo "----------------------------------"

compD: runD
	@echo "D----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteD/salida_D_esperada.txt ../testCases/suiteD/salidaDReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteD/arbol_D_esperado.txt arbol_D.txt
	@echo "----------------------------------"

compE: runE
	@echo "E----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteE/salida_E_esperada.txt ../testCases/suiteE/salidaEReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteE/arbol_E_esperado.txt arbol_E.txt
	@echo "----------------------------------"

compF: runF
	@echo "F----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteF/salida_F_esperada.txt ../testCases/suiteF/salidaFReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteF/arbol_F_esperado.txt arbol_F.txt
	@echo "----------------------------------"

compLL: runLL
	@echo "LL----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteLL/salida_AVL_LL_esperada.txt ../testCases/suiteLL/salidaAVL_LLReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteLL/arbol_AVL_LL_esperado.txt arbol_AVL_LL.txt
	@echo "----------------------------------"

compLR: runLR
	@echo "LR----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteLR/salida_AVL_LR_esperada.txt ../testCases/suiteLR/salidaAVL_LRReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteLR/arbol_AVL_LR_esperado.txt arbol_AVL_LR.txt
	@echo "----------------------------------"

compRL: runRL
	@echo "RL----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteRL/salida_AVL_RL_esperada.txt ../testCases/suiteRL/salidaAVL_RLReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteRL/arbol_AVL_RL_esperado.txt arbol_AVL_RL.txt
	@echo "----------------------------------"

compRR: runRR
	@echo "RR----------Comparando salida (stdout):\n"
	diff -q ../testCases/suiteRR/salida_AVL_RR_esperada.txt ../testCases/suiteRR/salidaAVL_RRReal.txt
	@echo "Comparando árbol:\n"
	diff -q ../testCases/suiteRR/arbol_AVL_RR_esperado.txt arbol_AVL_RR.txt
	@echo "----------------------------------"

valA: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteA/inicio_A.txt ../testCases/suiteA/partida_A.txt arbol_A.txt

valB: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteB/inicio_B.txt ../testCases/suiteB/partida_B.txt arbol_B.txt

valC: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteC/inicio_C.txt ../testCases/suiteC/partida_C.txt arbol_C.txt

valD: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteD/inicio_D.txt ../testCases/suiteD/partida_D.txt arbol_D.txt

valE: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteE/inicio_E.txt ../testCases/suiteE/partida_E.txt arbol_E.txt

valF: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteF/inicio_F.txt ../testCases/suiteF/partida_F.txt arbol_F.txt

valLL: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteLL/inicio_AVL_LL.txt ../testCases/suiteLL/partida_AVL_LL.txt arbol_AVL_LL.txt

valLR: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteLR/inicio_AVL_LR.txt ../testCases/suiteLR/partida_AVL_LR.txt arbol_AVL_LR.txt

valRL: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteRL/inicio_AVL_RL.txt ../testCases/suiteRL/partida_AVL_RL.txt arbol_AVL_RL.txt

valRR: all
	valgrind --track-origins=yes ./tarea2 ../testCases/suiteRR/inicio_AVL_RR.txt ../testCases/suiteRR/partida_AVL_RR.txt arbol_AVL_RR.txt


compAll: compA compB compC compD compE compF compLL compLR compRL compRR
