# Casos de prueba — Tarea 2: Slay the Code

Conjuntos de datos de entrada y salidas esperadas para autoevaluación. Todos los archivos
son texto plano ASCII/UTF-8 sin BOM, con separador `|` en `inicio.txt`.

## Invocación

```bash
./tarea2 <inicio.txt> <partida.txt> <arbol.txt>
```

- El tercer argumento es la ruta por defecto que usa `GUARDAR` cuando se invoca **sin**
  argumento (la Suite E lo usa así).
- La revisión compara **solo stdout** y el archivo `arbol.txt`, línea a línea y de forma
  literal. Los avisos de `stderr` (comando desconocido, argumento ausente/no numérico,
  avisos semánticos de carga) **no** se comparan. Las estructuras vacías **sí** se imprimen
  por stdout (`MANO: (vacia)`, `HORDA: (vacia)`, `(vacio)`) y **sí** se comparan.
  `VICTORIA`/`DERROTA` se imprimen como línea propia tras el comando que provoca la
  transición. La línea `[CARGA] ERROR` va por stdout y sí se compara.

## Convenciones de `inicio.txt`

| Sección      | TDA destino         | Columnas                        |
|--------------|---------------------|---------------------------------|
| `@GRIMORIO`  | AVL (clave = `ID`)  | `ID\|NOMBRE\|COSTE\|ATAQUE\|EFECTO` |
| `@BESTIARIO` | ABB (clave = `ID`)  | `ID\|NOMBRE\|VIDA\|ATAQUE`      |
| `@MAZO`      | Pila (fondo→tope)   | `ID`                            |
| `@HORDA`     | Cola (frente→fondo) | `ID`                            |

La primera línea no comentada tras cada etiqueta es el *header*. Las filas se insertan en
orden de aparición. `EFECTO ∈ {NINGUNO, FUEGO, HIELO, VENENO, CURACION}`; solo `CURACION`
tiene efecto mecánico (+3 de vida, tope 30). Claves duplicadas ⇒ aviso y se ignoran (se
conserva la primera aparición). `@RELIQUIAS` ya no existe: es una sección desconocida y
produce `[CARGA] ERROR` (código de salida 2).

## Suites

| Suite | Carpeta | Qué cubre |
|---|---|---|
| A | `suiteA/` | Caso normal: 3 turnos, 4 enemigos, `MATA`, `CURA`, contraataque, `GUARDAR` |
| B | `suiteB/` | Bordes: `MANO_LLENA`, `POS_INVALIDA`, `ENERGIA_INSUFICIENTE`, `MATA`, `VICTORIA`, `RECICLAJE`, `CURA +0` omitida; rotación RR |
| C | `suiteC/` | `DERROTA`, comandos ignorados tras `DERROTA`, `MAZO_VACIO` |
| D | `suiteD/` | `CONTRAATAQUE -0`, `VICTORIA` por `ATACAR`, `@MAZO` ausente |
| E | `suiteE/` | Solo `@GRIMORIO`: estructuras vacías, `VICTORIA` con horda inicial vacía, `GUARDAR` sin argumento |
| F | `suiteF/` | `MATA`+`CURA` en un mismo `JUGAR` (orden) y `JUGAR` de ataque con horda vacía (daño perdido) |
| AVL | `AVL/` | Rotaciones `RR`, `RL`, `LR`, `LL` y el ejercicio de clase (`LL,RR,RL,RR`) |

### Suite AVL
Cada caso (`AVL_LL`, `AVL_LR`, `AVL_RL`, `AVL_RR`, `AVL_CLASE`) tiene su
`inicio_AVL_*.txt`, `partida_AVL_*.txt`, `salida_AVL_*_esperada.txt` y
`arbol_AVL_*_esperado.txt`, y se ejecuta como:

```bash
./tarea2 AVL/inicio_AVL_LL.txt AVL/partida_AVL_LL.txt arbol_AVL_LL.txt
```

Ningún caso borde debe producir *segmentation fault*, corrupción de memoria ni fugas
(verificar con Valgrind).

## Verificación sugerida

El tercer argumento solo se usa cuando `GUARDAR` va **sin** argumento. En las suites
A–D, F y AVL cada `partida_*.txt` incluye `GUARDAR arbol_*.txt`, por lo que el archivo
se crea en el **directorio actual**, no en el tercer argumento:

```bash
# Suite A (partida_A.txt hace "GUARDAR arbol_A.txt" -> crea ./arbol_A.txt)
./tarea2 suiteA/inicio_A.txt suiteA/partida_A.txt /tmp/ignorado.txt > /tmp/salidaA.txt
diff arbol_A.txt       suiteA/arbol_A_esperado.txt
diff /tmp/salidaA.txt  suiteA/salida_A_esperada.txt

# Suite E (partida_E.txt hace "GUARDAR" sin argumento -> usa el 3er argumento;
# debe ser arbol_E.txt para que coincida con "GUARDADO arbol_E.txt")
./tarea2 suiteE/inicio_E.txt suiteE/partida_E.txt arbol_E.txt > /tmp/salidaE.txt
diff arbol_E.txt       suiteE/arbol_E_esperado.txt
diff /tmp/salidaE.txt  suiteE/salida_E_esperada.txt

# Fugas de memoria (en esta pasada no se comparan stdout ni arbol.txt)
valgrind --leak-check=full --show-leak-kinds=all \
         ./tarea2 suiteE/inicio_E.txt suiteE/partida_E.txt /tmp/x.txt
```
