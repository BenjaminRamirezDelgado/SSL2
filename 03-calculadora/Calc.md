# Calculadora Infija

## 1. Descripción del lenguaje

El lenguaje definido permite escribir expresiones aritméticas infijas que contienen números naturales, identificadores de variables, sumas y multiplicaciones.

El lenguaje utiliza una representación original para los números, definida mediante símbolos Unicode inspirados en las caras de un dado.

Se establecen las siguientes características:

- Los números representan valores decimales.
- Los identificadores son letras mayúsculas individuales del alfabeto inglés, de `A` a `Z`.
- Los operadores admitidos son la suma (`+`) y la multiplicación (`*`).
- La multiplicación tiene precedencia sobre la suma.
- No se permiten paréntesis ni asignaciones de valores a variables.
- Se permite ingresar varias expresiones en una misma ejecución, separadas por saltos de línea.
- Las expresiones se simplifican simbólicamente cuando es posible, sin asignar valores a las variables.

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
| `NEWLINE` | `\n` | Salto de línea que separa expresiones. |

Los espacios y las tabulaciones se ignoran y no generan tokens. No se permiten espacios dentro de un número codificado.

El fin de entrada se representa mediante el token especial `EOF`. Este no corresponde a una expresión regular, sino a la condición que indica que no quedan más caracteres por leer.

Los caracteres que no pertenezcan al lenguaje provocan un error léxico.

## 3. Especificación sintáctica

La sintaxis se define mediante una gramática BNF. El axioma de la gramática es `translation-unit`, que representa la totalidad de la entrada.

### 3.1. Gramática BNF

```bnf
translation-unit:
    EOF
    expression NEWLINE translation-unit
    expression EOF

expression:
    term expression-tail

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

- `translation-unit`: representa una entrada vacía o una secuencia de expresiones. Cada expresión puede finalizar con un salto de línea; también se admite que la última expresión termine directamente con el fin de entrada.
- `expression`: representa una expresión formada por un término y una posible continuación mediante sumas.
- `expression-tail`: permite incorporar más términos separados por el operador `PLUS`. La alternativa `ε` indica que no hay más sumas.
- `term`: representa un factor seguido de una posible continuación mediante multiplicaciones.
- `term-tail`: permite incorporar más factores separados por el operador `MULTIPLY`. La alternativa `ε` indica que no hay más multiplicaciones.
- `factor`: representa un número o un identificador.

La separación entre `expression` y `term` establece la precedencia de los operadores: las multiplicaciones se agrupan antes que las sumas. La gramática no presenta recursión izquierda, por lo que resulta adecuada para implementar un parser descendente recursivo.

### 3.3. Ejemplos sintácticos

Expresiones válidas:

```text
0⚀+0⚁
0⚁*0⚂
0⚀+0⚁*0⚂
A+0⚁
0⚁*A*0⚂
```

Expresiones inválidas:

```text
+
0⚀+
*A
0⚁**0⚂
AB+0⚀
```

Los ejemplos inválidos presentan operadores sin operandos, operadores consecutivos sin un operando intermedio o identificadores consecutivos sin un operador entre ellos.

## 4. Especificación semántica

La semántica del lenguaje establece cómo se interpretan y simplifican las expresiones sintácticamente válidas. La calculadora no asigna valores a los identificadores ni realiza sustituciones de variables. Su objetivo es simplificar las operaciones numéricas y conservar la estructura simbólica restante.

### 4.1. Números

Cada token `NUMBER` representa un número natural decimal. Su valor se obtiene interpretando cada secuencia de símbolos según la tabla de codificación definida en la especificación léxica y concatenando los dígitos correspondientes.

La representación numérica utilizada para mostrar los resultados es la misma que se emplea en la entrada.

### 4.2. Identificadores

Cada token `IDENTIFIER` representa una variable simbólica. Como el lenguaje no define asignaciones ni valores iniciales para las variables, estas se conservan durante la simplificación y no se sustituyen por valores numéricos.

### 4.3. Multiplicación

La multiplicación se aplica a los factores de un término respetando la precedencia establecida en la gramática.

Dentro de una cadena de multiplicaciones, los factores numéricos se multiplican entre sí, independientemente de la posición que ocupen entre los factores simbólicos. El producto resultante se ubica en la posición del primer factor numérico, conservando el orden relativo de los identificadores.

Si todos los factores son numéricos, el resultado es el producto numérico correspondiente.

Si algún factor numérico es cero, el resultado de toda la multiplicación es cero, independientemente de los identificadores que aparezcan en ella.

Ejemplos:

```text
0⚁*0⚂       → 0⚅
0⚁*A*0⚂     → 0⚅*A
A*0⚁*0⚂     → A*0⚅
A*0⚁*B*0⚂   → A*0⚅*B
00*A         → 00
```

### 4.4. Suma

La suma se aplica a los términos respetando la precedencia definida en la gramática.

Los sumandos numéricos consecutivos se suman y se reemplazan por un único número, ubicado en la posición del primer sumando numérico. Los términos simbólicos se conservan sin combinarlos algebraicamente.

Por ejemplo:

```text
0⚀+0⚁       → 0⚂
A+0⚁+0⚂     → A+0⚄
0⚀+A+0⚁     → 0⚀+A+0⚁
```

No se realizan transformaciones algebraicas adicionales, como combinar términos iguales, distribuir multiplicaciones sobre sumas o reordenar sumandos.

### 4.5. Precedencia y evaluación

La multiplicación tiene mayor precedencia que la suma. Las multiplicaciones se simplifican dentro de cada término antes de combinar los términos mediante sumas.

Las operaciones de igual precedencia se interpretan de izquierda a derecha. Las simplificaciones deben respetar el orden de los operadores y de los factores simbólicos, salvo las agrupaciones de constantes numéricas establecidas en las reglas anteriores.

### 4.6. Resultado

Por cada expresión válida de la entrada, la calculadora produce una línea con su expresión simplificada. La salida utiliza los operadores y la representación numérica definidos para el lenguaje.

Cada expresión se procesa independientemente de las demás.

### 4.7. Errores semánticos y desbordamiento

Si durante una operación numérica el resultado excede el rango representable por el tipo `int` de C, se informa un error por el flujo de error estándar y el programa termina con un código de salida distinto de cero.

La implementación debe detectar el desbordamiento antes de ejecutar una operación que pueda provocarlo.

Los errores léxicos y sintácticos se informan por separado de los errores semánticos o de desbordamiento.