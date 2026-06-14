# Trabajo Practico 1: Operaciones de Strings

Materia: Sintaxis y Semantica de los Lenguajes (SSL)

Curso: K2052

Grupo: 08

Anio de cursada: 2026, 1er cuatrimestre

## Integrantes del equipo

- FRUTOS, Agustin
  - Correo electronico: afrutos@frba.utn.edu.ar
  - Usuario de GitHub: agustinfrutos-utn

- LOPEZ, Santiago Ruben
  - Correo electronico: santlopez@frba.utn.edu.ar
  - Usuario de GitHub: santlopez-prog

- MUJICA MAMANI, Jonathan
  - Correo electronico: jmujicamamani@frba.utn.edu.ar
  - Usuario de GitHub: JoniMujica

- RAMIREZ DELGADO, Anderson Benjamin
  - Correo electronico: aramirezdelgado@frba.utn.edu.ar
  - Usuario de GitHub: BenjaminRamirezDelgado

- SCHIPPER, Brian
  - Correo electronico: bschipper@frba.utn.edu.ar
  - Usuario de GitHub: SchipperBrian

- VALENZISI, Bruno
  - Correo electronico: bvalenzisi@frba.utn.edu.ar
  - Usuario de GitHub: brunovalenzisi

## Sobre este repositorio

Este repositorio contiene la resolucion del Trabajo Practico 1: Operaciones de Strings para la asignatura Sintaxis y Semantica de los Lenguajes.

El trabajo se divide en tres partes:

1. Parte I: analisis comparativo del tipo de dato String entre C y otro lenguaje de programacion.
2. Parte II: desarrollo de una biblioteca propia de operaciones sobre strings, construida desde cero y sin utilizar las funciones de `<string.h>`.
3. Parte III: desarrollo de programas por linea de comandos que utilizan la biblioteca implementada.

## Contenido

- `01-Strings/AnálisisComparativo.md`: comparacion conceptual entre strings en C y Python.
- `01-Strings/String.md`: especificacion matematica de las operaciones.
- `01-Strings/String.h`: interfaz publica con precondiciones y poscondiciones.
- `01-Strings/String.c`: implementacion de la biblioteca.
- `01-Strings/StringTest.c`: pruebas con `assert`.
- `01-Strings/enlineas.c`: muestra cada argumento en una linea propia.
- `01-Strings/longitudes.c`: muestra la longitud de cada argumento.
- `01-Strings/mayorlongitud.c`: muestra el argumento de mayor longitud.
- `01-Strings/todosiguales.c`: indica si todos los argumentos son iguales.
- `01-Strings/suma.c`: suma los argumentos que representan enteros en base 10.
- `01-Strings/Makefile`: automatiza la compilacion de ejecutables y pruebas.

## Instrucciones de uso

Desde la carpeta `01-Strings`, compilar el proyecto completo:

```sh
make
```

Ejecutar las pruebas:

```sh
make test
```

Limpiar los archivos compilados:

```sh
make clean
```

En Windows con MinGW, usar:

```sh
mingw32-make
mingw32-make test
mingw32-make clean
```
