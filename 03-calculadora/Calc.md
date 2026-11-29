# Calculadora Infija

## 1. Descripción del lenguaje

El lenguaje definido permite escribir sentencias de asignación y expresiones aritméticas infijas que contienen números naturales, identificadores de variables, sumas y multiplicaciones.

El lenguaje utiliza una representación original para los números, definida mediante símbolos Unicode inspirados en las caras de un dado.

Se establecen las siguientes características:

- Los números representan valores decimales.
- Los identificadores son letras mayúsculas individuales del alfabeto inglés, de `A` a `Z`.
- Los operadores aritméticos admitidos son la suma (`+`) y la multiplicación (`*`).
- Las asignaciones utilizan el operador `=`.
- La multiplicación tiene precedencia sobre la suma.
- No se permiten paréntesis.
- Las variables deben declararse antes de ser utilizadas.
- Las asignaciones solamente permiten asignar un número a un identificador.
- Una nueva asignación a una variable previamente declarada actualiza su valor.
- Se permite ingresar varias sentencias en una misma ejecución, separadas por saltos de línea.

## 2. Especificación léxica

### 2.1. Representación de los números

Cada dígito decimal se representa mediante una pareja de símbolos. La correspondencia definida es la siguiente:

| Dígito decimal | Representación |
|---:|:---|
| 0 | `00` |
| 1 | `0⚀` |
| 2 | `0⚁` |
| 3 | `0⚂` |
| 4 | `0⚃` |
| 5 | `0⚄` |
| 6 | `0⚅` |
| 7 | `⚅⚀` |
| 8 | `⚅⚁` |
| 9 | `⚅⚂` |

Un número se forma concatenando una o más parejas válidas, manteniendo el valor decimal habitual.

Por ejemplo:

- `0⚀` representa el número decimal 1.
- `0⚅` representa el número decimal 6.
- `⚅⚀` representa el número decimal 7.
- `0⚀⚅⚀` representa el número decimal 17.

### 2.2. Tokens y expresiones regulares

Las siguientes expresiones regulares describen los tokens del lenguaje.

| Token | Expresión regular | Descripción |
|---|---|---|
| `NUMBER` | `(00\|0⚀\|0⚁\|0⚂\|0⚃\|0⚄\|0⚅\|⚅⚀\|⚅⚁\|⚅⚂)+` | Uno o más dígitos codificados consecutivos. |
| `IDENTIFIER` | `[A-Z]` | Una única letra mayúscula. |
| `PLUS` | `\+` | Operador de suma. |
| `MULTIPLY` | `\*` | Operador de multiplicación. |
| `ASSIGN` | `=` | Operador de asignación. |
| `NEWLINE` | `\n` | Salto de línea que separa sentencias. |

Los espacios y las tabulaciones se ignoran y no generan tokens. No se permiten espacios dentro de un número codificado.

El fin de entrada se representa mediante el token especial `EOF`. Este no corresponde a una expresión regular, sino a la condición que indica que no quedan más caracteres por leer.

Los caracteres que no pertenezcan al lenguaje provocan un error léxico.

## 3. Especificación sintáctica

La sintaxis se define mediante una gramática BNF. El axioma de la gramática es `translation-unit`, que representa la totalidad de la entrada.

### 3.1. Gramática BNF

```bnf
translation-unit:
    EOF
    statement NEWLINE translation-unit
    statement EOF

statement:
    IDENTIFIER statement-identifier-tail
    NUMBER term-tail expression-tail

statement-identifier-tail:
    ASSIGN NUMBER
    term-tail expression-tail

expression-tail:
    PLUS term expression-tail
    ε

term:
    factor term-tail

term-tail:
    MULTIPLY factor term-tail
    ε

factor:
    NUMBER
    IDENTIFIER
```

### 3.2. Descripción de las reglas

- `translation-unit`: representa una entrada vacía o una secuencia de sentencias. Cada sentencia puede finalizar con un salto de línea; también se admite que la última sentencia termine directamente con el fin de entrada.
- `statement`: representa una asignación o una expresión aritmética.
- `assignment`: representa la asignación de un número a un identificador.
- `expression`: representa una expresión formada por un término y una posible continuación mediante sumas.
- `expression-tail`: permite incorporar más términos separados por el operador `PLUS`. La alternativa `ε` indica que no hay más sumas.
- `term`: representa un factor seguido de una posible continuación mediante multiplicaciones.
- `term-tail`: permite incorporar más factores separados por el operador `MULTIPLY`. La alternativa `ε` indica que no hay más multiplicaciones.
- `factor`: representa un número o un identificador.

La separación entre `expression` y `term` establece la precedencia de los operadores: las multiplicaciones se agrupan antes que las sumas.

La gramática no presenta recursión izquierda, por lo que resulta adecuada para implementar un parser descendente recursivo.

### 3.3. Ejemplos sintácticos

Sentencias válidas:

```text
0⚀+0⚁
0⚁*0⚂
0⚀+0⚁*0⚂
A+0⚁
0⚁*A*0⚂
A=0⚀
B=0⚁
C=⚅⚀
```

Sentencias inválidas:

```text
+
0⚀+
*A
0⚁**0⚂
AB+0⚀
=A+0⚁
A=
A=A+0⚁
B=A
```

Los ejemplos inválidos presentan operadores sin operandos, operadores consecutivos sin un operando intermedio, identificadores consecutivos sin un operador entre ellos o asignaciones que no respetan la sintaxis definida.

## 4. Especificación semántica

La semántica del lenguaje establece cómo se interpretan y evalúan las sentencias sintácticamente válidas.

La calculadora utiliza una tabla de símbolos para almacenar los valores asociados a los identificadores. Las variables deben declararse antes de ser utilizadas y sus valores pueden actualizarse mediante nuevas asignaciones.

### 4.1. Números

Cada token `NUMBER` representa un número natural decimal.

Su valor se obtiene interpretando cada secuencia de símbolos según la tabla de codificación definida en la especificación léxica y concatenando los dígitos correspondientes.

La representación numérica utilizada para mostrar los resultados es decimal.

### 4.2. Identificadores

Cada token `IDENTIFIER` representa una variable identificada mediante una letra mayúscula.

Para poder utilizar una variable, esta debe haber sido declarada previamente mediante una asignación.

Cuando se encuentra un identificador durante la evaluación de una expresión, se consulta su valor asociado en la tabla de símbolos.

Si el identificador no fue declarado previamente, se produce un error semántico y el programa termina con un código de salida distinto de cero.

### 4.3. Asignaciones

Una asignación asocia un identificador con un valor numérico.

Su sintaxis es:

```text
IDENTIFIER = NUMBER
```

Al procesar una asignación, se almacena el valor numérico asociado al identificador en la tabla de símbolos.

Si el identificador no había sido declarado, se incorpora a la tabla de símbolos.

Si ya había sido declarado, su valor anterior se reemplaza por el nuevo valor.

Las asignaciones no producen una salida por pantalla.

Ejemplo:

```text
A=0⚁
B=0⚂
A=0⚃
A+B
```

Salida:

```text
7
```

### 4.4. Multiplicación

La multiplicación se aplica a los factores de un término respetando la precedencia establecida en la gramática.

Antes de realizar una operación, los identificadores se reemplazan por sus valores asociados en la tabla de símbolos.

Los factores se multiplican entre sí y el resultado es un único valor numérico.

Si alguno de los factores es cero, el resultado de toda la multiplicación es cero.

Ejemplos:

```text
0⚁*0⚂       → 6
A=0⚁
A*0⚂        → 6
A=0⚁
B=0⚂
A*B         → 6
00*A        → 0
```

### 4.5. Suma

La suma se aplica a los términos respetando la precedencia definida en la gramática.

Antes de realizar una operación, los identificadores se reemplazan por sus valores asociados en la tabla de símbolos.

Los sumandos se procesan y se obtiene un único resultado numérico.

Ejemplos:

```text
0⚀+0⚁       → 3
A=0⚁
A+0⚂        → 5
A=00
A+0⚁        → 2
```

### 4.6. Precedencia y evaluación

La multiplicación tiene mayor precedencia que la suma. Las multiplicaciones se evalúan dentro de cada término antes de combinar los términos mediante sumas.

Las operaciones de igual precedencia se interpretan de izquierda a derecha.

Los identificadores se reemplazan por sus valores antes de realizar las operaciones correspondientes.

### 4.7. Tabla de símbolos y alcance de las variables

La tabla de símbolos almacena los identificadores declarados y sus respectivos valores numéricos.

Su contenido se mantiene durante toda la ejecución del programa.

Las asignaciones y las expresiones se procesan secuencialmente, por lo que una asignación afecta únicamente a las sentencias posteriores.

Las variables no declaradas no tienen un valor predeterminado y no pueden utilizarse en expresiones.

### 4.8. Resultado

Por cada expresión válida de la entrada, la calculadora produce una línea con su resultado numérico expresado en formato decimal.

Las asignaciones actualizan la tabla de símbolos y no generan resultados por pantalla.

Cada sentencia se procesa independientemente desde el punto de vista sintáctico, pero comparte la misma tabla de símbolos durante toda la ejecución.

### 4.9. Errores semánticos y desbordamiento

Si se utiliza una variable que no fue declarada previamente, se informa un error semántico por el flujo de error estándar y el programa termina con un código de salida distinto de cero.

Si durante una operación numérica el resultado excede el rango representable por el tipo `uint32_t` de C, se informa un error por el flujo de error estándar y el programa termina con un código de salida distinto de cero.

La implementación debe detectar el desbordamiento antes de ejecutar una operación que pueda provocarlo.

Los errores léxicos, sintácticos y semánticos se informan por separado de los errores de desbordamiento.