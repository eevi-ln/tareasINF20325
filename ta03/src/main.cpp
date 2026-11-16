#include <iostream>
#include <fstream>
#include <string>

#include "Digrafo.hpp"
#include "EstructurasAuxiliares.hpp"
#include "Grafo.hpp"
#include "Logistica.hpp"
#include "Tipos.hpp"

#define TODOCOUT 1
//#define output std::cout

/*
* Resumen:
*	Función para leer el archivo de consultas y
*	escribir la salida al archivo de salida.
*	Se lee línea por línea el archivo que se 
*	encuentra en el path relativo dado como input.
*	En el caso de comandos que esperan un argumento
*	se lee lo siguiente disponible en el buffer.
*	Esta función en si no contiene nada de la
*	lógica del funcionamiento de cada comando, más
*	bien solo sirve como una capa interprete que
*	llama a la función adecuada vinculada al
*	comando recibido.
* Input:
*	std::string*
*	const pathConsultas : puntero al string que contiene
*	el path relativo donde encontrar el archivo de
*	consultas
*	const pathSalida : puntero al string que contiene
*	el path relativo donde escribir el archivo de salida	
* Output:
*	bool
*	false : si hay problemas leyendo el archivo en el
*	path entregado para consultas, o si no se logra
*	crear y escribir el archivo de salida en el path
*	dado.
*	true : si funciona adecuadamente la función
*/
bool leerConsultas(const std::string* pathConsultas, const std::string *pathSalida, grafo* topologia, digrafo* rutas)
{
	std::fstream consultas(*pathConsultas, std::ios::in);
	std::fstream output(*pathSalida, std::ios::out);

	if(!consultas.is_open() || !output.is_open())
		return false;

//	no me funcionó xd
//	std::ostream output(salida.rdbuf());
//	if(!TODOCOUT)
//		output.rdbuf(salida.rdbuf());

	int nConsultas;
	consultas >> nConsultas;

	std::string comando;

	while(nConsultas--)
	{
		consultas >> comando;
		output << comando;

		if(comando == "SUGERIR")
		{
			elem id;
			consultas >> id;

			output << " " << id << ": ";
			lista* result = sugerir(*topologia, id);

			if(!result->size())
				output << "NINGUNO" << endl;
			else
				result->print(output);

			delete[] result;
		}

		else if(comando == "HUB")
			output << ": " << hub(*topologia) << "\n";
			
		else if(comando == "ZONAS")
			output << ": " << zonas(*topologia) << "\n";

		else if(comando == "COBERTURA")
		{
			elem id;
			consultas >> id;
			output << " " << id << ": "
			<< cobertura(*topologia, id) << "\n";
		}
		
		else if(comando == "CRITICOS")
		{
			lista* result = criticos(*topologia);

			output << ": ";
			if(!result->size())
				output << "NINGUNO" << endl;
			else
				result->print(output);

			delete[] result;
		}

		else if(comando == "RUTA")
      		{
      			elem origen, destino;

			consultas >> origen >> destino;
			
			//rutas->print(std::cout);

			int costo = 0;
			lista* result = ruta(*rutas, origen, destino, &costo);
			output << " " << origen << " " << destino << ": ";
			if(costo == -1)
				output << "INALCANZABLE" << endl;
			else{
				output << "costo: " << costo << ", camino ";
				result->print(output);
			}
			delete[] result;
			
      		}

		else if(comando == "CONGESTION")
		{
			output << ": ";
			lista* result = congestion(*rutas);
			if(!result->size()) output << "NINGUNO" << endl;
			else result->print(output);

			delete[] result;
		}
	}

	consultas.close();
	output.close();

	return true;
}

/*
* Resumen:
* 	Punto de partida de la tarea, recibe por stdin la
*	ruta relativa del archivo datos, flujos y consultas
*	y además el nombre del archivo de salida a crear.
*	Luego procesa adecuadamente el archivo de datos
*	y el de flujos, creando el grafo y el digrafo, y
*	poblandolos con los arcos indicados.
*	El procesamiento del archivo de consultas y la 
*	escritura al archivo de salida se modulariza y se
*	hace todo dentro de la función leerConsultas.
* Input:
*	None.
* Output:
*	int : 
*	Código de salida 1 si hubo algún error en la lectura
*	del archivo datos.
*	Código de salida 2 si hubo algún error en la lectura
*	del archivo flujos.
*	Código de salida 3 si hubo algún error en la lectura
*	del archivo consultas o probleas creando el archivo
*	salida.
*	Código de salida 0 si todo funcionó como corresponde.
*/
int main()
{
	std::string pathDatos;
	std::string pathFlujos;
	std::string pathConsultas;
	std::string pathSalida;

	std::cin >> pathDatos;
	std::cin >> pathFlujos;
	std::cin >> pathConsultas;
	std::cin >> pathSalida;

//=-=-=-DATOS-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//
	std::fstream datos(pathDatos, std::ios::in);

	int nNodos, nArcos;
	datos >> nNodos >> nArcos;

	grafo topologia(nNodos);

	elem a, b;
	while(nArcos--)
	{
		datos >> a >> b;
		topologia.insertarArco(a, b);
	}
	//topologia.print(std::cout);
	//std::cout << "\n";
	datos.close();

//=-=-=-FLUJOS=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//
	std::fstream flujos(pathFlujos, std::ios::in);

	flujos >> nNodos >> nArcos;

	digrafo rutas(nNodos);

	elem origen, destino;
	int peso;

	while(nArcos--)
	{
		flujos >> origen >> destino >> peso;
		rutas.insertarArco(origen, destino, peso);
	}
	//rutas.print(std::cout);

	//std::cout << "\n";
	flujos.close();

//=-=-=-CONSULTAS Y SALIDA=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=//
	leerConsultas(&pathConsultas, &pathSalida, &topologia, &rutas);

	return 0;
}

/*
* Resumen:
*
* Input:
*
* Output:
*
*/
