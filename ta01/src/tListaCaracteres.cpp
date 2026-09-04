#include "tListaCaracteres.hpp"

//bool tListaCaracteres::resize()
/* 
* Resumen:
* 	Duplica el tamaño de la lista basada en arreglos.
*
* Input:
* 	None.  *
* Output:
*	bool
*	true  : Logra alocar la memoria.
*	false : Falla al solicitar el bloque de memoria.
*/
bool tListaCaracteres::resize()
{
	maxSize *= 2;
	char* temp = new char[maxSize];
	if(temp == nullptr) return false;

	for(int i = 0; i < listSize; i++)
	{
		temp[i] = listArray[i];
	}
	delete listArray[];
	listArray = temp;

	return true;
}

//tListaCaracteres::tListaCaracteres()
/* 
* Resumen:
*	Constructor por defecto, da capacidad máxima
*	inicial DEFAULT_CAPACITY 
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

//tListaCaracteres::tListaCaracteres(int)
/* 
* Resumen:
*	Constructor con capacidad máxima inicial.
*
* Input:
*	int
*	iMaxSize : capacidad máxima dada.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres(int iMaxSize)
	: listSize(0), maxSize(iMaxSize), curr(0)
{
	listArray = new char[maxSize];
}

//tListaCaracteres::tListaCaracteres(const char*, int)
/* 
* Resumen:
*	Constructor que inicializa el objeto con listArray
*	como un arreglo de caracteres dado.
*
* Input:
*	const char*
*	cString : arreglo dinámico de caracteres.
*
*	int
*	nMaxSize : Capacidad máxima inicial, suficiente
*		   para contener el cString dado.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres(const char* cString, int nMaxSize)
	: listSize(nMaxSize), maxSize(nMaxSize), curr(0)
{
	listArray = new char[maxSize];
	for(int i = 0; i < maxSize; i++) listArray[i] = cString[i];
}
//tListaCaracteres::~tListaCaracteres()
/* 
* Resumen:
*	Destructor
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

//tListaCaracteres::moveToPos()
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
	if(nPos < 0 || nPos >= listSize) return false;
	curr = nPos;

	return true;
}

//tListaCaracteres::moveToStart()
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

	return;
}

//tListaCaracteres::moveToEnd()
/* 
* Resumen:
*	Mueve curr a posición listSize.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void tListaCaracteres::moveToEnd()
{
	moveToPos(listSize);
}

//tListaCaracteres::get()
/* 
* Resumen:
*	Entrega el caracter en la posición del curr.
*
* Input:
*	None.
*
* Output:
*	char
*	Caracter en la posición del curr.
*/
char tListaCaracteres::get() const
{
	if(curr >= listSize) return '';
	return listArray[curr];
}

//tListaCaracteres::set(char)
/* 
* Resumen:
*	Setear el elemento en posicion curr a nChar
*
* Input:
*	None.
*
* Output:
*	None.
*/
tListaCaracteres::set(char);

//tListaCaracteres::append()
/* 
* Resumen:
*	Agrega un caracter al final del arreglo dinámico.
*	Llama a resize si el arreglo no tiene capacidad
*	suficiente.
*
* Input:
*	None.
*
* Output:
*	None.
*/
void append(const char nChar)
{
	moveToEnd();
	if(listSize == maxSize) resize();
	else listSize++;
	set(nChar);

}

//tListaCaracteres::insert()
/* 
* Resumen:
*	Entrega el caracter en la posición del curr.
*
* Input:
*	None.
*
* Output:
*	char en la posición del curr.
*/
//bool insert(const char nChar)
//{

}

//tListaCaracteres::getSize()
/* 
* Resumen:
*	Entrega el tamaño actual del arreglo dinámico.
*
* Input:
*	None.
*
* Output:
* 	int tamaño máximo actual.
*/

int tListaCaracteres::getSize()
{
	return listSize;
}

//tListaCaracteres::getCapacity()
/* 
* Resumen:
*	Entrega la capacidad máxima del arreglo dinámico.
*
* Input:
*	None.
*
* Output:
* 	int capacitdad máxima actual.
*/
int tListaCaracteres::getCapacity()
{
	return maxSize;
}
