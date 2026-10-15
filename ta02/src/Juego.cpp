#include "Juego.hpp"

int minimo(int a, int b)
{ return a < b ? a : b }

int maximo(int a, int b)
{ return a > b ? a : b }

void robar(tPila* mazo, tPila* descarte, Carta* mano, int* contador)
{
	//							"ROBAR -> "
	std::cout << "ROBAR -> ";
	//							"MANO_LLENA"
	if(*contador == MAX_MANO)
	{
		std::cout << "MANO_LLENA\n"
		return;
	}

	//							"RECICLAJE: descarte ->mazo"
	if(mazo->vacio() && !descarte->vacio())
	{
		while(!descarte->vacio())
			mazo->push(descarte->pop());

		std::cout << "RECICLAJE: descarte -> mazo\n";
	}
	
	//							"MAZO_VACIO"
	if(mazo->vacio())
	{
		std::cout << "MAZO_VACIO\n";
		return;
	}
	
	//							"<id> (mano=<n>)"
	mano[(*contador)++] = mazo->pop();
	std::cout << mano[(*contador)-1].id << " (mano=" << *contador << ")\n";

	return;
}

void jugar(tCola* horda, tPila* descarte, Carta* mano, int* vida, int* energia, int* contador, int pos)
{
	//							"JUGAR <pos> -> "
	std::cout << "JUGAR " << pos << " -> ";
	//							"POS_INVALIDA"
	if(!(pos >= 1 && pos <= *contador)
	{
		std::cout << "POS_INVALIDA\n";
		return;
	}
	
	//							"ENERGIA_INSUFICIENTE"
	if(mazo[pos-1].coste > energia)
	{
		std::cout << "ENERGIA_INSUFICIENTE\n";
		return;
	}

	energia -= mazo[pos-1].coste;
	//							"<id> (energia=<e>)"
	std::cout << mazo[pos-1].id << " (energia=" << energia << ")";
	if(!horda->vacio())
	{
		horda->frenteRef().vida -= mazo[pos-1].ataque;
	}

	//							" MATA <idE>"
	if(horda->frenteRef().vida <= 0)
		std::cout << " MATA " << horda->frenteRef().id;

	//							" CURA +<n>"
	if(mazo[pos-1].fx == efecto::CURACION && vida < 30)
	{
		std::cout << " CURA +" << minimo(30-vida, 3);
		vida = minimo(30, vida+3);
	}
	std::cout << "\n";

	contador--;
	for(int i = pos-1; i < *contador; i++)
	{
		mano[i] = mano[i+1];
	}

	return;
}

void descartar(tPila* descarte, Carta* mano, int* contador, int pos)
{	
	//							"DESCARTAR <pos> -> "
	std::cout << "DESCARTAR " << pos << " -> ";

	//							"POS INVALIDA"
	if(!(pos >= 1 && pos <= *contador))
	{
		std::cout << "POS_INVALIDA\n";
		return;
	}

	//							"<id>"
	descarte->push(mazo[pos-1])
	std::cout << mazo[pos-1].id << "\n";

	(*contador)--;
	for(int i = pos-1; i < *contador; i++)
	{
		mano[i] = mano[i+1];
	}

	return;
}

void atacar(tCola* horda, Carta* mano, int* vida, int* energia, int* turno)
{
	//							"ATACAR -> "
	std::cout << "ATACAR -> ";

	//							"HORDA_VACIA"
	if(horda->vacia())
	{
		std::cout << "HORDA_VACIA\n";
		return;
	}

	//							"dmg=<n> turno=<t>"
	(*turno)++;
	std::cout << "dmg=" << minimo(4, horda->frenteRef().vida)
		  << "turno=" << *turno;

	//				j			" MATA <idE>"
	if(horda->frenteRef().vida <= 0)
	{
		std::cout << " MATA " << horda->frenteRef().id;
		horda->desencolar();
		*energia = 3;
		return;
	}
	
	//							" CONTRAATAQUE -<n> (hp=<h>)"
	std::cout << " CONTRAATAQUE -" 			
		  << minimo(*vida, horda->frenteRef().ataque)
		  << " (hp=" << maximo(0, vida - horda->frenteRef.ataque);
	(*vida) -= horda->frenteRef
	if(*vida < 0){ *vida = 0; return; }
	// muere el jugador :c 

	*energia = 3;

}

void imprimirMano(Carta* mano, int* contador)
{
	std::cout << "MANO: ";
	if(*contador == 0) std::cout << "(vacia)\n";
	for(int i = 0; i < *contador; i++)
	{
		std::cout << mano[i].id
			  << ((i == (*contador)-1) ? '\n' : ' ');
	}
	return;
}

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
			  << ((i == horda->tamanio()-1) ? '\n' : ' '));
		horda->encolar(horda->desencolar());
	}

	return;
}

void imprimirBestiario(const tABB* bestiario)
{
	std::cout << "BESTIARIO (in-orden): ";
	if(bestiario->vacio()){ std::cout << "(vacio)\n"; return; }

	bestiario->inOrden(std::cout);

	return;
}

void imprimirAVL(const tAVL* grimorio)
{
	grimorio->preOrden(std::cout);
	std::cout << "\n";
	grimorio->inOrden(std::cout);
	std::cout << "\n";

	return;
}

void guardar(tAVL* grimorio, const std::string* arch)
{
	std::fstream output(*arch, std::ios::out);

	if(!output.is_open()) 
	{
		std::cerr << "No se pudo abrir el archivo " 
			  << *arch << " para la escritura del AVL\n";
		return;
	}

	grimorio->preOrden(output);
	fstream << "\n";
	grimorio->inOrden(output);

	std::cout << "GUARDADO " << *arch << "\n";
}
