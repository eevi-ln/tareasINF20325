# Tarea 3 INF20325 202602

## Integrantes

- 202573108-8 : Evi Lambert

- 202573123-1 : Jesus Uzcanga

# Funcionamiento de nuestro código

Al ejecutar `./tarea3` el programa espera recibir por `stdin` las rutas relativas de los archivos `datos`, `flujos` y `consultas` y además la ruta relativa donde crear el archivo `salida`. Decidimos esta manera de obtener los paths de los archivos ya que no se especifica otra en el enunciado.

Una vez que se reciben estas rutas, se lee primero el archivo de `datos`, creándose el grafo y poblándolo con los arcos que se leen. Luego se lee y procesa `flujos`, nuevamente creando la estructura digrafo y agregando los arcos. Finalmente se lee el archivo consultas línea por linea, y se ejecuta cada comando delegando el funcionamiento a las funciones que están definidas en el archivo `Logistica.cpp`.

Sin contar los 2 TDA de grafos que son el core de la tarea, usamos 3 estructuras auxiliares en el desarrollo de esta:

1. **Lista simplemente enlazada:** La utilizamos para todo contexto donde se necesita almacenar nodos en arreglos que no tienen tamaño conocido desde un inicio, por ejemplo lo usamos para almacenar el resultado de funciones que entregan múltiples nodos (Ej: `sugerir_rutas_alternativas`). También lo utilizamos directamente dentro de nuestra implementación de grafo; cada nodo en verdad es una lista que contiene sus vecinos.

2. **Cola:** Utilizamos esta estructura para facilitar el recorrido del grafo, específicamente la usamos para el recorrido a lo ancho y para `sugerir_rutas_alternativas`.

3. **Min Heap:** Usamos esta cola de prioridad para permitir una optimización de nuestra implementación de Dijkstra, al mantener almacenados los nodos con una prioridad determinada por menor valor de distancia, quitando la necesidad de recorrer la lista en $O(n)$.

Justificación de complejidad de `centros_en_congestion`: Nuestro método recorre todos los nodos con el primer for $O(|V|)$, luego recorre todos los arcos, recorriendo los vecinos salientes de cada nodo $O(|E|)$, finalmente recorre todos los nodos de nuevo para filtrar $O(|V|)$, esto termina teniendo una complejidad total $O(|V| + |E|)$

## Especificaciones de compilación

Compilamos esta tarea con el `makefile` que se encuentra en la carpeta `src/`. Nuestro código fue compilado y testeado con las siguiente configuraciones de máquina:

| Máquina | Sistema Operativo | Versión Compilador | Notas |
| - | - | - | - |
| MacBook Neo | macOS Tahoe 26.6.2 | g++ Apple clang 21.0.0 | No funciona valgrind |
| MacBook Air 2020 | macOS Sonoma 14.8.7 | g++ Apple clang 16.0.0 | No funciona valgrind |
| PC Torre | Debian por wsl en Windows 10 | g++ Debian 14.2.0-19 | None |
| labcompsanfrancisco | Fedora Linux | g++ 15.2.1 (Red Hat) | None |


Se puede testear el funcionamiento de la tarea con los distintos testcases que se encuentran en la carpeta `testCases`. Cada uno de estos se puede ejecutar fácilmente con su respectivo `make run<X>` y además se puede verificar que se maneja adecuadamente la memoria dinámica con `make val<X>`, con X = \{1, 2, 3, 4, 5, 6\}.

