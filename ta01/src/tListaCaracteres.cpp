#include "tListaCaracteres.hpp"

//bool tListaCaracteres::resize()
/* 
* Resumen:
* 	Duplica el tamaño de la lista basada en arreglos.
*
* Input:
* 	None.  *
* Output:
*	true  : logra alocar la memoria.
*	false : falla al solicitar el bloque de memoria.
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
*	Constructor por defecto, da capacidad máxima inicial 1.
*
* Input:
*	None.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres()
	: listSize(0), maxSize(DEFAULT_CAPACITY)
{
	listArray = new char[maxSize];
}

//tListaCaracteres::tListaCaracteres(size_t)
/* 
* Resumen:
*	Constructor con capacidad máxima inicial.
*
* Input:
*	size_t iMaxSize : capacidad máxima dada.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres(size_t iMaxSize)
	: listSize(0), maxSize(iMaxSize)
{
	listArray = new char[maxSize];
}

//tListaCaracteres::~tListaCaracteres()
/* 
* Resumen:
*	Constructor con capacidad máxima inicial.
*
* Input:
*	size_t iMaxSize : capacidad máxima dada.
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
*	size_t nPos : nueva posición.
*
* Output:
*	true  : logra actualizar curr
*	false : nPos excede tamaño actual de la lista.
*/
bool tListaCaracteres::moveToPos(size_t nPos)
{
	if(nPos >= listSize) return false;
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
bool tListaCaracteres::moveToStart(size_t nPos)

//tListaCaracteres::moveToEnd()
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
bool tListaCaracteres::moveToEnd()
{
	this->moveToPos(listSize-1);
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
*	char en la posición del curr.
*/
char tListaCaracteres::get() const
{
	return listArray[curr];
}

//tListaCaracteres::append()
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
void append(const char nChar)
{
	this->moveToEnd();
////	this->insert(nChar);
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
	
