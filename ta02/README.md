# Tarea 2 INF20325 202602

## Integrantes

- 202573108-8 : Evi Lambert

- 202573123-1 : Jesus Uzcanga

# Funcionamiento de nuestro código

Nuestro código sigue el flujo lógico mencionado en el enunciado de la tarea.  
Al ejecutar `./tarea2` con los argumentos necesarios lo primero que se hace es revisar que el formato de entrada del archivo de inicio sea correcto para luego crear todas las estructuras necesarias de la tarea, la mayoría de las estructuras están hechas con tipos de datos abstractos como pilas, colas y arboles de búsqueda. Después revisa el archivo partida para poder procesar todos los comandos solicitados uno por uno usando las funciones de `juego.cpp` y los métodos públicos de las estructuras. Al encontrar en comando "guardar" guarda el AVL del grimorio recorrido en pre-orden y en in-orden en un archivo.

## Espicificaciones de compilación

Compilamos esta tarea con el `makefile` que se encuentra en la carpeta `src/`. Nuestro código fue compilado y testeado con las siguiente configuraciones de máquina:

| Máquina | Sistema Operativo | Versión Compilador | Notas |
| - | - | - | - |
| MacBook Neo | macOS Tahoe 26.6.2 | g++ Apple clang 21.0.0 | No funciona valgrind |
| MacBook Air 2020 | macOS Sonoma 14.8.7 | g++ Apple clang 16.0.0 | No funciona valgrind |
| PC Torre | Debian por wsl en Windows 10 | g++ Debian 14.2.0-19 | None |
| MacBook Pro Core 2 Duo 2019 | Elementary Linux | g++ Ubuntu 7.5.0-3 | None |

Se puede correr todos los testcases dados en el `.zip` presente en AULA con `make run<X>`, estos redirigen el
output de `stdout` a un archivo `salida<X>Real.txt` para facilitar la posterior comparación con la salida
esperada. Se puede manualmente comparar las salidas de nuestro código, se puede hacer automáticamente con
`make comp<X>`, o también se pueden comparar todos los testcases juntos con `make compAll` y luego `./verificar.sh`, esto dirá por consola cuantos testcases resultan en la salida esperada. Se puede limpiar el ambiente de trabajo con `make clean`que eliminará todos los archivos creados al compilar y correr la tarea.
