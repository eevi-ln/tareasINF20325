#include "tDocumento.hpp"

#include <iostream>
#include <fstream>

//nombreFunc
/* 
* Resumen:
*	Lectura estructurada del archivo binario. Recibe la los caracteres de cada nodo
*	y los inicializa correctamente y 'vincula' con su parrafo correspondiente.
*
* Input:
*	tDocumento* doc	: puntero al documento al que se le agregan las estructuras leidas.
*	path 		:
*
* Output:
*	true  		: logra abrir el archivo y lo lee correctamente.
*	false 		: error al abrir el archivo.
*/
bool loadBinaryChunks(tDocumento* doc, const std::string& path)
{
	std::fstream binFile;
	binFile.open(path, ios::binary | ios::in)

	int totalChunks;
	binFile.read((char*)&totalChunks, sizeof(int));

	int chunkSize;
	binFile.read((char*)&chunkSize, sizeof(int));

	while(totalChunks--)
	{
		int bytesUtiles;
		binFile.read((char*)&bytesUtiles, sizeof(int));
		






	return;
}

//nombreFunc
/* 
* Resumen:
*
* Input:
*
* Output:
*/
void processCommands(tDocumento* doc, const std::string& path, const std::string& defaultOutputPath)
{
	return;
}

//nombreFunc
/* 
* Resumen:
*
* Input:
*
* Output:
*/
void exportPlainTxt(const tDocumento* doc, const std::string& outputPath)
{
	return;
}

int main(int argc, char** argv[])
{
	return 0;
}
