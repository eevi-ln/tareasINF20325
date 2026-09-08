#include "tListaCaracteres.hpp"

/* 
* Resumen:
* 	Duplica el tamaño de la lista basada en arreglos.
*
* Input:
* 	None.

* Output:
*	bool
*	true  : Logra alocar la memoria.
*	false : Falla al solicitar el bloque de memoria.
*/
bool tListaCaracteres::resize()
{
	char* temp = new char[maxSize*2];
	if(temp == nullptr) return false;

	maxSize*=2;

	for(int i = 0; i < listSize; i++)
	{
		temp[i] = listArray[i];
	}
	delete[] listArray;
	listArray = temp;

	return true;
}

/* 
* Resumen:
*	Constructor por defecto, da capacidad máxima inicial
*	DEFAULT_CAPACITY.
*
* Input:
*	None.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres()
	: listSize(0), maxSize(DEFAULT_CAPACITY), curr(0)
{
	listArray = new char[maxSize];
}

/* 
* Resumen:
*	Constructor con capacidad máxima inicial.
*
* Input:
*	int iMaxSize : Capacidad máxima dada.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres(int iMaxSize)
	: listSize(0), maxSize(iMaxSize), curr(0)
{
	listArray = new char[maxSize];
}

/* 
* Resumen:
*	Constructor que inicializa el objeto con listArray
*	como un arreglo de caracteres dado.
*
* Input:
*	const char* cString : Arreglo dinámico de caracteres.
*
*	int len : Largo de cString, es la capacidad máxima inicial.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres(const char* cString, int len)
	: listSize(len), maxSize(len), curr(0)
{
	listArray = new char[maxSize];
	for(int i = 0; i < maxSize; i++) listArray[i] = cString[i];
}

/* 
* Resumen:
*	Destructor, libera la memoria alocada por el arreglo
*	dinámico
*
* Input:
*	None.
*
* Output:
*	None.
*/
tListaCaracteres::~tListaCaracteres()
{
	delete[] listArray;
}

/* 
* Resumen:
*	Intenta mover el curr a la posición dada.
*
* Input:
*	int nPos : nueva posición.
*
* Output:
*	bool
*	true  : logra actualizar curr
*	false : nPos excede tamaño actual de la lista.
*/
bool tListaCaracteres::moveToPos(int nPos)
{
	if(nPos < 0 || nPos > listSize || nPos >= maxSize) {
		return false;
	}
	curr = nPos;
	return true;
}

/* 
* Resumen:
*	Mueve curr a posición 0.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tListaCaracteres::moveToStart()
{
	moveToPos(0);
}

/* 
* Resumen:
*	Mueve curr a posición listSize-1.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tListaCaracteres::moveToEnd()
{
	moveToPos(listSize-1);
}

/* 
* Resumen:
*	Mueve curr una posición para atrás.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tListaCaracteres::movePrev()
{
	moveToPos(curr-1);
}

/* 
* Resumen:
*	Mueve curr una posición para adelante.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tListaCaracteres::moveNext()
{
	moveToPos(curr+1);
}

/* 
* Resumen:
*	Entrega el caracter en la posición del curr.
*
* Input:
*	None.
*
* Output:
*	char, caracter en la posición del curr.
*/
char tListaCaracteres::get() const
{
	if(curr >= listSize) return '\0';
	return listArray[curr];
}

/* 
* Resumen:
*	Setear el elemento en posicion curr a nChar
*
* Input:
*	char
*	nChar : Caracter a poner en la posición del curr.
*
* Output:
*	None.
*/
void tListaCaracteres::set(char nChar)
{
	if(curr > listSize || curr >= maxSize) return;
	listArray[curr] =  nChar;
}

/* 
* Resumen:
*	Inserta un caracter entremedio de listArray en el curr. 
*	'Shiftea' los caracteres que estén a la derecha del curr.
*	Se llama resize() si no tiene tamaño suficiente.
*	Si el curr ya está al final del arreglo es equivalente a
*	llamar append(nChar)
*
* Input:
*	char nChar : Caracter a insertar.
*
* Output:
*	bool
*	true  : Logró insertar el elemento
*	false : Sólo ocurre en el caso que falle la solicitud del
*	bloque de memoria internamente en el resize.
*/
bool tListaCaracteres::insert(char nChar)
{
	if(listSize == maxSize)
	{
		if(!resize()) return false;
	}
	else if(curr == listSize) return append(nChar);

	for(int i = listSize; i > curr; i--)
	{
		listArray[i] = listArray[i-1];
	}
	set(nChar);
	listSize++;

	return true;
}

/* 
* Resumen:
*	Elimina el elemento en la posición del curr.
*	'Shiftea' todos los elementos a su derecha una posición
*	hacia la izquierda.
*	No hace nada si el arreglo ya está vacio.
*
* Input:
*	None.
*
* Output:
*	char, retorna el valor eliminado.
*/
char tListaCaracteres::erase()
{
	if(listSize == 0 || curr == listSize) return '\0';

	char result = get();
	for(int i = curr; i < listSize-1; i++)
	{
		listArray[i] = listArray[i+1];
	}
	if(curr == listSize-1){
		curr--;
	}
	listSize--;

	return result;
}

/* 
* Resumen:
*	Agrega un caracter al final del arreglo dinámico.
*	Llama a resize si el arreglo no tiene capacidad
*	suficiente.
*
* Input:
*	char nChar : Caracter a agregar
*
* Output:
*	bool
*	true  : Logró agregar al elemento.
*	false : Sólo ocurre en el caso que falle la solicitud del
*	bloque de memoria internamente en el resize.
*/
bool tListaCaracteres::append(char nChar)
{
	
	if(listSize == maxSize) 
	{
		if(!resize()) return false;
	}
	
	listSize++;
	listArray[listSize-1] = nChar;
	
	return true;
}

/* 
* Resumen:
*	Agrega el contenido del cstring al final de la linea.
*	Hace uso de la función append, por ende está
*	simplemente implementada la revisión de tamaño máximo,
*	y el resize se hace cuantas veces sea necesaio.
*
* Input:
*	const char* cString : Arreglo dinámico de caracteres.
*
*	int len : Largo de cString dado
*
* Output:
*	None.
*/
void tListaCaracteres::concat(const char* cString, int len)
{
	for(int i = 0; i < len; i++)
		append(cString[i]);
}

/* 
* Resumen:
*	Vacía la lista, dejandola con tamaño 0.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tListaCaracteres::clear()
{
	curr = listSize = 0;
}

/* 
* Resumen:
*	Entrega el elemento en la posición dada de forma NO editable.
*	Es decir, no entrega un puntero al elemento.
*
* Input:
*	int pos : posición del elemento que se quiere acceder. 
*
* Output:
* 	char, caracter en la posicion pedida.
*/
char tListaCaracteres::at(int pos) const
{
	if(pos < 0 || pos >= listSize) return '\0';
	return listArray[pos];
}

/* 
* Resumen:
*	Entrega el tamaño actual del arreglo dinámico.
*
* Input:
*	None.
*
* Output:
* 	int, tamaño actual.
*/
int tListaCaracteres::getSize()
{
	return listSize;
}

/* 
* Resumen:
*	Entrega la capacidad máxima del arreglo dinámico.
*
* Input:
*	None.
*
* Output:
* 	int, capacitdad máxima actual.
*/
int tListaCaracteres::getCapacity()
{
	return maxSize;
}

/* 
* Resumen:
*	Retorna una copia del contenido del arreglo como string.
*	Este método es para facilitar exportación por stream.
*
* Input:
*	None.
*
* Output:
*	None.
*/
std::string tListaCaracteres::asString()
{
	std::string result(listArray);

	return result;
}

/* 
* Resumen:
*	Imprime en pantalla toda la linea, usado para debugueo.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tListaCaracteres::print(){
	for(int i = 0; i<listSize; i++){
		if(i == curr){
			std::cout << "[" << listArray[i] << "]";
		}else{
			std::cout << listArray[i];
		}
	}
	std::cout << std::endl;
}

/* 
* Resumen:
*	Sobreescritura del operator '=', crea una
*	lista de caracteres igual a otra linea dada
*	y la retorna.
*
* Input:
*	const tListaCaracteres& otra: linea a copiar.
*
* Output:
*	tListaCaracteres, nueva linea igual a otra.
*/
tListaCaracteres& tListaCaracteres::operator=(const tListaCaracteres& otra) {
    if (this == &otra) {
        return *this;
    }

    delete[] listArray; 

    this->listSize = otra.listSize;
    this->maxSize = otra.maxSize;
	this->curr = otra.curr;

    this->listArray = new char[this->maxSize];
    for (int i = 0; i < this->listSize; i++) {
        this->listArray[i] = otra.listArray[i];
    }

    return *this;
}
