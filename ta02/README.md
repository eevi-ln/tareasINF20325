# Tarea 2 INF20325 202602

## Integrantes

- 202573108-8 : Evi Lambert

- 202573123-1 : Jesus Uzcanga

# Funcionamiento de nuestro código

Nuestro código sigue el flujo lógico mencionado en el enunciado de la tarea.  
Al ejecutar `./tarea2` con los argumentos necesarios lo primero que se hace es importar las estructuras presentes en el archivo binario dado, leyendo cada chunk y extrayendo el contenido de las lineas, populando los parrafos adecuados y agregando estos al objeto documento.  
Posteriormente se procesan los comandos de edición de texto linea por linea. Estos comandos trabajan directamente sobre las estructuras de linea en sus parrafos correspondientes. Los comandos que modifican la cantidad de caracteres en una linea llaman al reflow correspondiente; este mismo tiene integrada la revisión de si es necesario o no aplicar su funcionalidad. Finalmente nuestro código termina con el procesamiento del comando de `"GUARDAR"`, imprimiento el contenido de todos los tNodoLinea en orden en un archivo de salida (de ruta dada o default).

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
esperada. Se puede manualmente comparar las salidas de nuestro código, o se puede hacer automáticamente con
`make comp<X>`.
