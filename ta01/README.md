# Tarea 1 INF20325 202602

## Integrantes

- 202573108-8 : Evi Lambert

- 202573123-4 : Jesus Uzcanga

# Funcionamiento de nuestro código

Nuestro código sigue el flujo lógico mencionado en el enunciado de la tarea.  
Al ejecutar `./tarea` con los argumentos necesarios lo primero que se hace es importar las estructuras presentes en el archivo binario dado, leyendo cada chunk y extrayendo el contenido de las lineas, populando los parrafos adecuados y agregando estos al objeto documento.  
Posteriormente se procesan los comandos de edición de texto linea por linea. Estos comandos trabajan directamente sobre las estructuras de linea en sus parrafos correspondientes. Los comandos que modifican la cantidad de caracteres en una linea llaman al reflow correspondiente; este mismo tiene integrada la revisión de si es necesario o no aplicar su funcionalidad.
Finalmente nuestro código termina con el procesamiento del comando de `"GUARDAR"`, imprimiento el contenido de todos los tNodoLinea en orden en un archivo de salida (de ruta dada o default).

## Espicificaciones de compilación

Compilamos esta tarea con el `makefile` que se encuentra en la carpeta `src/`. Nuestro código fue compilado y testeado con las siguiente configuraciones de máquina:

| Máquina | Sistema Operativo | Versión Compilador | Notas |
| - | - | - | - |
| MacBook Neo | macOS Tahoe 26.6.2 | g++ Apple clang 21.0.0 | None |
| MacBook Air año | macOS ver en **sobre mi mac** | revisa en c++ --version | None |
| PC Torre | Windows 10 | wsl c++ revisar  | None |
| PC Torre | Debian version | revisar | Máquina virtual |
| MacBook Pro Core 2 Duo 2019 | Elementary Linux | revisar | None |
