#include "tDocumento.hpp"

#include <iostream>
#include <fstream>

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
			

			tListaCaracteres tempLine(contenido, len);
//			std::0cout<<"test7\n";
			tNodoParrafo* tempPar = doc->getOrCreatePar(idParrafo);
//			std::cout << "test8\n";
			tempPar->info.append(&tempLine);

//			std::cout << "test9\n";

//			doc->getOrCreatePar(idParrafo)->info.append(&tempLine);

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

	binFile.close();
	return true;
}

/* 
* Resumen:
*	Escribe todos los contenidos estructurados del documento
*	dado en un archivo.
*
* Input:
*	tDocumento*
*	tDocumento del cual exportar todo el texto.
*
*	std::string&
*	outputPath
*	Path donde será creado o sobreescrito el archivo resultante.
*
* Output:
*	None.
*/
void exportPlainTxt(const tDocumento* doc, const std::string& outputPath)
{
	std::fstream outputFile;
	outputFile.open(outputPath, std::ios::out);

	if(!outputFile.is_open()) return;

	tNodoParrafo* cursorPar = doc->getHead();
	while(cursorPar->next != nullptr)
	{
		cursorPar = cursorPar->next;

		tNodoLinea* cursorLine = cursorPar->info.getHead();
		while(cursorLine->next !=  nullptr)
		{
			cursorLine = cursorLine->next;
			for(int i = 0; i < cursorLine->info.getSize(); i++)
			{
				outputFile << cursorLine->info.at(i);
				std::cout << cursorLine->info.at(i);
			}
			if(!(cursorLine->next == nullptr && cursorPar->next == nullptr)) outputFile << '\n';
			std::cout << '\n';
		}
		if(cursorPar->next != nullptr) outputFile << '\n';
		std::cout << '\n';
	}

	outputFile.close();
	return;
}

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
*	None.
*/
void processCommands(tDocumento* doc, const std::string& commandsPath, const std::string& defaultOutputPath)
{
	std::fstream commandsFile;
	commandsFile.open(commandsPath, std::ios::in);

	if(!commandsFile.is_open()) return;

	int counter = 1;
	std::string command = "";
	while(commandsFile)
	{
		commandsFile >> command;
		std::cout << "linea : " << counter++ << " , " << command << " : \n";
		if(command == "GUARDAR")
		{
			if(commandsFile.eof())
			{
				exportPlainTxt(doc, defaultOutputPath);
		
				commandsFile.close();
				return;
			}
		
			std::string arch;
			commandsFile >> arch;
			exportPlainTxt(doc, arch);
		
			commandsFile.close();
			return;
		}
		else if(command == "FUSIONAR_LINEA")
		{
			int p, l1, l2;
			commandsFile >> p >> l1 >> l2;
			//std::cout << p << " " << l1 << " " << l2 << endl;

			doc->getOrCreatePar(p)->info.fusionarLineas(l1, l2);
		}
		else if(command == "APPEND_LINEA")
		{
			int p, l;
			std::string text;
			commandsFile >> p >> l;

			commandsFile.ignore(1);
			std::getline(commandsFile, text);
		
			//std::cout << p << " " << l << " " << text << "\n";

			tNodoParrafo* nPar = doc->getOrCreatePar(p);
//			std::cout << "AAAAA XD \n";
//			std::cout << "APPEND TEST" << nPar->info.getHead()->linNum<<"\n";
			tNodoLinea* nLine = nPar->info.getLine(l);

			char* cString = new char[text.length()];
			for(size_t i = 0; i < text.length(); i++) cString[i] = text[i];
			nLine->info.concat(cString, text.length());
			
			delete[] cString;

			nPar->info.reflowPush(nLine);
		}
		else if(command == "INSERTAR_CHAR")
		{
			int p, l, c;
			char x;

			commandsFile >> p >> l >> c >> x;

			//std::cout << p << " " << l << " " << c << " " << x << "\n";

			tNodoParrafo* nPar = doc->getOrCreatePar(p);
			tNodoLinea* nLine = nPar->info.getLine(l);

			nLine->info.moveToPos(c);
			nLine->info.insert(x);

			nPar->info.reflowPush(nLine);
		}
		else if(command == "BORRAR_CHAR")
		{
			int p, l, c;
			commandsFile >> p >> l >> c;

			//std::cout << p << " " << l << " " << c << "\n";

			tNodoParrafo* nPar = doc->getOrCreatePar(p);
			tNodoLinea* nLine = nPar->info.getLine(l);

			nLine->info.moveToPos(c);
			nLine->info.erase();

			nPar->info.reflowPull(nLine);
		}
	}
	return;
}

int main(int /*argc*/, char** argv)
{
	std::string bin(argv[1]);
	std::string commands(argv[2]);
	std::string output(argv[3]);

	tDocumento documento;
	loadBinaryChunks(&documento, bin);
	std::cout << "\nfinished binary import\n";
	processCommands(&documento, commands, output);
	std::cout << "\nfinished processing commands\n";

	return 0;
}
