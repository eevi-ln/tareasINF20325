#include "tListaCaracteres.hpp"

//bool tListaCaracteres::resize()
/* 
* Resumen:
* 	Duplica el tamaño de la lista basada en arreglos.
*
* Input:
* 	None.  *
* Output:
*	true si logra alocar la memoria.
*	false si falla al solicitar el bloque de memoria.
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
*	Constructor con capacidad máxima inicial.
*
* Input:
*	size_t iMaxSize : capacidad máxima dada.
*
* Output:
*	None.
*/
tListaCaracteres::tListaCaracteres(size_t iMaxSize)
	: listSize(iMaxSize), maxSize(iMaxSize)
{
	listArray = new char[maxSize];
}
