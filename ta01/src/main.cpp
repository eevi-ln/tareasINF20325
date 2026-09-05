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
	binFile.open(path, std::ios::binary | std::ios::in);

	int totalChunks;
	binFile.read((char*)&totalChunks, sizeof(int));

	int chunkSize;
	binFile.read((char*)&chunkSize, sizeof(int));

//	std::cout << totalChunks << " " << chunkSize << "\n";
	while(totalChunks--)
	{
//		std::cout << "chunks left: " << totalChunks << "\n";

		int bytesUtiles;
		binFile.read((char*)&bytesUtiles, sizeof(int));

//		std::cout << "bytes used : " << bytesUtiles << "\n";

		int bytesUsed = 0;
		for(;bytesUsed < bytesUtiles;)
		{
			int idParrafo;
			binFile.read((char*)&idParrafo, sizeof(int));
			bytesUsed += sizeof(int);

			int cantCaracteres;
			binFile.read((char*)&cantCaracteres, sizeof(int));
			bytesUsed += sizeof(int);

			int len = cantCaracteres;
			char* contenido = new char[cantCaracteres];
			for(int j = 0; j < cantCaracteres; j++, bytesUsed++)
				binFile.read(&contenido[j], sizeof(char));
			
			tListaCaracteres tempLine = tListaCaracteres(contenido, len);

			tNodoParrafo* tempParNode = doc->getOrCreatePar(idParrafo);
			tempPar->append(tempLine);

/*
			std::cout << "idParrafo : " << idParrafo << "\n"
				  << "cant      : " << cantCaracteres << "\n"
				  << "contenido : ";
			for(int j = 0; j < len; j++) std::cout << contenido[j];
			std::cout << "\n";
			for(int j = 0; j < 15; j++) std::cout << "-";
			std::cout << "\n\n";
*/

			delete[] contenido;
		}

/*
		for(int j = 0; j < 30; j++) std::cout << "*";
		std::cout << "\n";
*/

		binFile.ignore(chunkSize - bytesUsed);
	}
	return true;
}

//nombreFunc
/* 
* Resumen:
*
* Input:
*
* Output:
*/
//void processCommands(tDocumento* doc, const std::string& path, const std::string& defaultOutputPath)
//{
//	return;
//}

//nombreFunc
/* 
* Resumen:
*
* Input:
*
* Output:
*/
//void exportPlainTxt(const tDocumento* doc, const std::string& outputPath)
//{
//	return;
//}

int main()
{
	loadBinaryChunks("../archivos/documento.bin");

	return 0;
}
