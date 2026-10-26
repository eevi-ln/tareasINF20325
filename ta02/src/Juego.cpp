#include "Juego.hpp"

/*
* Resumen:
*	Retorna el mínimo entre dos números enteros.
* Input:
*	int
*	a : Número 1
*	b : Número 2
* Output:
*	int : El mínimo de los dos números entregados.
*/
int minimo(int a, int b)
{ return a < b ? a : b; }

/*
* Resumen:
*	Retorna el máximo entre dos números enteros.
* Input:
*	int
*	a : Número 1
*	b : Número 2
* Output:
*	int : El máximo de los dos números entregados.
*/
int maximo(int a, int b)
{ return a > b ? a : b; }

/*
* Resumen:
*	Maneja la lógica de robar una carta del mazo y situarla
*	en el tope de la mano. Además se maneja correctamente
*	el reciclaje del descarte en caso de tener mazo vacío.
* Input:
*	tPila*
*	mazo : Puntero al mazo de cartas.
*	descarte : Puntero al descarte.
*
*	Carta*
*	mano : Puntero a la primera posición del arreglo
*	estático mano.
*
*	int*
*	contador : Puntero al contador que maneja el tamaño
*	actual de la mano.
*
*	bool
*	derrota : Flag de si ya fue derrotado el jugador. No se
*	hace nada en caso de ser verdadera.
* Output:
*	None.
*/
void robar(tPila* mazo, tPila* descarte, Carta* mano, int* contador, bool derrota)
{
	if(derrota) return;
	//							"RECICLAJE: descarte ->mazo"
	if(mazo->vacia() && !descarte->vacia())
	{
		while(!descarte->vacia())
			mazo->push(descarte->pop());

		std::cout << "RECICLAJE: descarte -> mazo\n";
	}

	//							"ROBAR -> "

	std::cout << "ROBAR -> ";
	//							"MANO_LLENA"
	if(*contador == MAX_MANO)
	{
		std::cout << "MANO_LLENA\n";
		return;
	}
	
	//							"MAZO_VACIO"
	if(mazo->vacia())
	{
		std::cout << "MAZO_VACIO\n";
		return;
	}
	
	//							"<id> (mano=<n>)"
	mano[(*contador)++] = mazo->pop();
	std::cout << mano[(*contador)-1].id << " (mano=" << *contador << ")\n";

	return;
}

/*
* Resumen:
*	Maneja la lógica de jugar la carta de la mano en la
*	posición dada (1-indexada). Hace el tratamiento 
*	adecuado de la carta, manejando cuando debe hacer daño,
*	cuando curar, entre otros, tiene revisión de límites
*	incorporada.
*	Además maneja correctamente el estado de la victoria
*	en caso de que tenga que ser actualizado, y emite el
*	aviso.
* Input:
*	tCola*
*	horda : Puntero a la horda de enemigos.
*
*	tPila*
*	descarte : Puntero al descarte.
*
*	Carta*
*	mano : Puntero a la primera posición del arreglo
*	estático mano.
*
*	int*
*	vida : Variable vida usada en los comandos, es la vida  
*	del jugador.
*	energia : Variable energía usada en los comandos. Es
*	la energía del jugador.
*	contador : Puntero al contador que maneja el tamaño
*	actual de la mano.
*
*	int
*	pos : Posición 1-indexada de la carta que se quiere
*	jugar. 
*
*	bool*
*	avisoVictoria : Puntero a la variable que maneja si ya
*	se avisó la victoria del jugador, para no repetirlo.
*
*	bool
*	derrota : Flag de si ya fue derrotado el jugador. No se
*	hace nada en caso de ser verdadera.
* Output:
*	None.
*/
void jugar(tCola* horda, tPila* descarte, Carta* mano, int* vida, int* energia, int* contador, int pos, bool* avisoVictoria, bool derrota)
{
	if(derrota) return;
	//							"JUGAR <pos> -> "
	std::cout << "JUGAR " << pos << " -> ";
	//							"POS_INVALIDA"
	if(!(pos >= 1 && pos <= *contador))
	{
		std::cout << "POS_INVALIDA\n";
		return;
	}
	
	//							"ENERGIA_INSUFICIENTE"
	if(mano[pos-1].coste > *energia)
	{
		std::cout << "ENERGIA_INSUFICIENTE\n";
		return;
	}

	*energia -= mano[pos-1].coste;
	//							"<id> (energia=<e>)"
	std::cout << mano[pos-1].id << " (energia=" << *energia << ")";
	if(!horda->vacia())
	{
		horda->frenteRef().vida -= mano[pos-1].ataque;
	//							" MATA <idE>"
		if(horda->frenteRef().vida <= 0)
		{
			std::cout << " MATA " << horda->frenteRef().id;
			horda->desencolar();
		}
	}

	//							" CURA +<n>"
	if(mano[pos-1].fx == efecto::CURACION && *vida < 30)
	{
		std::cout << " CURA +" << minimo(30-(*vida), 3);
		*vida = minimo(30, (*vida)+3);
	}
	std::cout << "\n";

	if(horda->vacia() && !(*avisoVictoria))
	{
		std::cout << "VICTORIA\n";
		*avisoVictoria = true;
	}

	descarte->push(mano[pos-1]);
	(*contador)--;
	for(int i = pos-1; i < *contador; i++)
	{
		mano[i] = mano[i+1];
	}

	return;
}

/*
* Resumen:
*	Implementa la función de descartar la carta en la
*	posición dada. Se preocupa de actualizar la cantidad de
*	cartas en la mano con la variable contador modificada
*	mediante puntero.
* Input:
*	tPila*
*	descarte : Puntero a la pila de descarte de cartas.
*
*	Carta*
*	mano : Puntero a la primera posición del arreglo
*	estático mano.
*
*	int*
*	contador : Puntero al contador que maneja el tamaño
*	actual de la mano.
*
*	int
*	pos : Posición 1-indexada de la carta que se quiere
*	jugar. 
*
*	bool
*	derrota : Flag de si ya fue derrotado el jugador. No se
*	hace nada en caso de ser verdadera.
*
* Output:
*	None.
*/
void descartar(tPila* descarte, Carta* mano, int* contador, int pos, bool derrota)
{	
	if(derrota) return;
	//							"DESCARTAR <pos> -> "
	std::cout << "DESCARTAR " << pos << " -> ";

	//							"POS INVALIDA"
	if(!(pos >= 1 && pos <= *contador))
	{
		std::cout << "POS_INVALIDA\n";
		return;
	}

	//							"<id>"
	descarte->push(mano[pos-1]);
	std::cout << mano[pos-1].id << "\n";

	(*contador)--;
	for(int i = pos-1; i < *contador; i++)
	{
		mano[i] = mano[i+1];
	}

	return;
}

/*
* Resumen:
*	Se preocupa de implementar toda la lógica del ataque
*	básico. Ataca al enemigo ubicado al frente en la horda
*	trunca la cantidad de daño realizado acorde a la vida
*	máxima del enemigo y el daño efectivo que permite.
*	Maneja los turnos mediante la modificación del valor
*	por puntero. Se encarga de actualizar el estado de la
*	jugada con avisoVictoria y derrota. Además modifica la
*	vida y energía según corresponde.
* Input:
*	tCola*
*	horda : Horda de enemigos
*
*	int*
*	vida : Variable vida usada en los comandos, es la vida  
*	del jugador.
*	energia : Variable energía usada en los comandos. Es
*	la energía del jugador.
*	turno : Variable turno usada en los comandos.
*
*	bool*
*	avisoVictoria : Puntero a la variable que maneja si ya
*	se avisó la victoria del jugador, para no repetirlo.
*	derrota : Puntero a la flag de si ya fue derrotado el 
*	jugador. No se hace nada en caso de ser verdadera. Se 
*	modifica a verdadera si la vida del jugador llega a 0.
* Output:
*	None.
*/
void atacar(tCola* horda, int* vida, int* energia, int* turno, bool* avisoVictoria, bool* derrota)
{
	if(*derrota) return;
	//							"ATACAR -> "
	std::cout << "ATACAR -> ";

	//							"HORDA_VACIA"
	if(horda->vacia())
	{
		std::cout << "HORDA_VACIA\n";
		if(!(*avisoVictoria))
		{
			std::cout << "VICTORIA\n";
			*avisoVictoria = true;
		}
		return;
	}

	//							"dmg=<n> turno=<t>"
	(*turno)++;
	std::cout << "dmg=" << minimo(DMG, horda->frenteRef().vida)
		  << " turno=" << *turno;
	
	horda->frenteRef().vida = maximo(horda->frenteRef().vida-DMG, 0);

	//							" MATA <idE>"
	if(horda->frenteRef().vida <= 0)
	{
		std::cout << " MATA " << horda->frenteRef().id << "\n";
		horda->desencolar();
		*energia = 3;
		if(horda->vacia() && !(*avisoVictoria))
		{
			std::cout << "VICTORIA\n";
			*avisoVictoria = true;
		}
		return;
	}
	
	//							" CONTRAATAQUE -<n> (hp=<h>)"
	std::cout << " CONTRAATAQUE -" 			
		  << minimo(*vida, horda->frenteRef().ataque)
		  << " (hp=" << maximo(0, (*vida) - horda->frenteRef().ataque) << ")\n";
	(*vida) = maximo(*vida - horda->frenteRef().ataque, 0);
	if(*vida == 0)
	{
		std::cout << "DERROTA\n";
		*derrota = true;
	}
	// muere el jugador :c 

	*energia = 3;

}

/*
* Resumen:
*	Simplemente imprime por stdout los IDs de las cartas
*	actualmente en la mano del jugador.
* Input:
*	Carta*
*	const mano : Puntero a la primera posición del arreglo
*	estático mano.
*
*	int
*	contador : Contador que maneja el tamaño de la mano.
* Output:
*	None.
*/
void imprimirMano(const Carta* mano, int contador)
{
	std::cout << "MANO: ";
	if(contador == 0) std::cout << "(vacia)\n";
	for(int i = 0; i < contador; i++)
	{
		std::cout << mano[i].id
			  << ((i == (contador)-1) ? '\n' : ' ');
	}
	return;
}

/*
* Resumen:
*	Simplemente imprime por stdout todos los enemigos que
*	componen la horda.
* Input:
*	tCola*
*	horda : Puntero a la horda. No puede ser const ya que se
*	recorre la horda ciclando con encolar y desencolar.
* Output:
*	None.
*/
void imprimirHorda(tCola* horda)
{
	//							"HORDA: "
	std::cout << "HORDA: ";
	if(horda->vacia()) std::cout << "(vacia)\n";

	Enemigo e;
	for(int i = 0; i < horda->tamanio(); i++)
	{
		e = horda->frenteValue();
		std::cout << e.id << "(vida=" << e.vida << ")"
			  << ((i == horda->tamanio()-1) ? '\n' : ' ');
		horda->encolar(horda->desencolar());
	}

	return;
}

/*
* Resumen:
*	Simplemente imprime por stdout el recorrido in-orden del
*	bestiario.
* Input:
*	tABB*
*	const bestiario : Puntero al bestiario que será impreso.
* Output:
*	None.
*/
void imprimirBestiario(const tABB* bestiario)
{
	std::cout << "BESTIARIO (in-orden):\n";
	if(bestiario->vacio()){ std::cout << "  (vacio)\n"; return; }

	bestiario->inOrden(std::cout);

	return;
}

/*
* Resumen:
*	Simplemente imprime por stdout los recorridos del
*	grimorio.
* Input:
*	tAVL*
*	const grimorio : Puntero al grimorio que será impreso.
* Output:
*	None.
*/
void imprimirAVL(const tAVL* grimorio)
{
	grimorio->guardarRecorridos(std::cout);
	return;
}

/*
* Resumen:
*	Guarda los recorridos del AVL del grimorio en el
*	archivo de dirección dada. Esta función siempre 
*	recibe un nombre de archivo dado que la revisión
*	de argumento ya fue hecha antes en el main (ver
*	conteo de argumentos en cargarComandos)
*	Simplemente se hace uso del método
*	guardarRecorridos del AVL.
* Input:
*	tAVL*
*	const grimorio : Puntero al grimorio que será guardado.
*
*	std::string*
*	const arch : Puntero al string que almacena el nombre
*	del archivo de salida.
* Output:
*	None.
*/
void guardar(const tAVL* grimorio, const std::string* arch)
{
	std::fstream output(*arch, std::ios::out);

	if(!output.is_open()) 
	{
		std::cerr << "No se pudo abrir el archivo " 
			  << *arch << " para la escritura del AVL\n";
		return;
	}

	grimorio->guardarRecorridos(output);

	std::cout << "GUARDADO " << *arch << "\n";
}
