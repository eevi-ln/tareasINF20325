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
*	tDocumento* 
*	doc : puntero al documento al que se le agregan las estructuras leidas.
*
*	const std::string&
*	binPath : path al archivo binario con la data por leer.
*
* Output:
*	true  : logra abrir el archivo y lo lee correctamente.
*	false : error al abrir el archivo.
*/
bool loadBinaryChunks(tDocumento* doc, const std::string& binPath)
{
	std::fstream binFile;
	binFile.open(binPath, std::ios::binary | std::ios::in);
	if(!binFile.is_open()) return false;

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

//processCommands()
/* 
* Resumen:
*	Lee línea por línea un archivo con comandos a ejecutar
*	sobre un documento.
*
* Input:
*	tDocumento*
*	Puntero al documento sobre el cual hacer todos los cambios.
*
*	const std::string&
*	commandsPath : path del archivo de comandos por leer.
*	defaultOutputPath : path por defecto al
*	cual escribir el plaintext si no se entrega uno al invocar
*	el comando GUARDAR.
*
* Output:
*/
void processCommands(tDocumento* doc, const std::string& commandsPath, const std::string& defaultOutputPath)
{
	std::fstream commandsFile;
	commandsFile.open(commandsPath, std::ios::in);

	if(!commandsFile.is_open()) return false;

	std::string command = "";
	while((std::cin >> commando) && command != "GUARDAR")
	{
		if(command == "FUSIONAR_LINEA")
		{
			int p, l1, l2;
			commandsFile >> p >> l1 >> l2;
			doc->getOrCreatePar(p)->fusionarLineas(l1, l2);
		}
		else if(command == "APPEND_LINEA")
		{
			int p, l;
			std::string text;
			commandsFile >> p >> l >> text;

			tNodoParrafo* nPar = doc->getOrCreatePar(p);
			tNodoLinea* nLine = nPar->info.getLine(l);

			char* cString = new char[text.len];
			for(int i = 0; i < text.len; i++) cString[i] = text[i];
			nLine->concat(cString, text.len);

			nPar->info.reflowPush(nLine);
		}
		else if(command == "INSERTAR_CHAR")
		{
			int p, l, c
			char x;
			commandsFile >> p >> l >> c >> x;
			tNodoParrafo* nPar = doc->getOrCreatePar(p);
			tNodoLinea* nLine = nPar->info.getLine(l);

			nLine->info.moveToPos(c);
			nLine->info.insert(x);

			nPar->info.reflow(nLine);
		}
		else if(command == "BORRAR_CHAR")
		{
			int p, l, c;
			commandsFile >> p >> l >> c;

			tNodoParrafo* nPar = doc->getOrCreatePar(p);
			tNodoLinea* nLine = nPar->info.getLine(l);

			nLine->info.moveToPos(c);
			nLine->info.erase();

			nPar->info.reflow(nLine);
		}
	}
	
	if(commandsFile.eof())
	{
		exportPlainTxt(doc, defaultOutputPath);
		return;
	}

	std::string arch;
	commandsFile >> arch;
	exportPlainTxt(doc, arch);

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
//void exportPlainTxt(const tDocumento* doc, const std::string& outputPath)
//{
//	return;
//}

int main()
{
	tDocumento documento;
	loadBinaryChunks(&documento, "../archivos/documento.bin");

	return 0;
}
