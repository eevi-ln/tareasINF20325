CXX = g++
CFLAGS = -Wall -Wextra

all: main.cpp tDocumento.o tParrafo.o tListaCaracteres.o 
	$(CXX) $(CFLAGS) $^ -o tarea1

tDocumento.o: tDocumento.cpp tDocumento.hpp
	$(CXX) $(CFLAGS) -c $^

tParrafo.o: tParrafo.cpp tParrafo.hpp
	$(CXX) $(CFLAGS) -c $^

tListaCaracteres.o: tListaCaracteres.cpp tListaCaracteres.hpp
	$(CXX) $(CFLAGS) -c $^

.PHONY: clean
clean:
	rm -f *.o *.swp *.pch *.out *.swp main tarea1 *.gch restaurado.txt vgcore*
	rm -r *.dSYM

run:
	./tarea1 ../archivos/documento.bin ../archivos/comandosFix.txt ../archivos/resultado.txt

run2:
	./tarea1 ../archivos/test_doc.bin ../archivos/test_cmds.txt ../archivos/restauradxd.txt

val:
	valgrind --leak-check=full --track-origins=yes ./tarea1 ../archivos/documento.bin ../archivos/comandosFix.txt ../archivos/resultado.txt

compare:
	diff ../archivos/resultado.txt restaurado.txt
