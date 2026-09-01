# Formalización del lenguaje `decimal-constant`

Según la definición del estándar C23:

```text
decimal-constant:
    nonzero-digit
    decimal-constant 'opt digit

nonzero-digit:
    one of 1 2 3 4 5 6 7 8 9
```

La comilla simple (`'`) es opcional y puede utilizarse como separador entre dígitos.

Por ejemplo, pertenecen al lenguaje:

```text
1
12
123
1'2
12'34
1'234'567
```

No pertenecen al lenguaje:

```text
0
01
'123
123'
123''456
```

> Nota: el signo `-` no forma parte de `decimal-constant`. Si el lenguaje que se está implementando permite números negativos, el signo debe ser tratado por una producción superior.

---

## i. Por extensión utilizando operaciones de strings y de conjuntos

Definimos los siguientes conjuntos:

```text
D  = {0,1,2,3,4,5,6,7,8,9}

NZ = {1,2,3,4,5,6,7,8,9}

S  = {'}
```

Donde:

- `D` es el conjunto de dígitos.
- `NZ` es el conjunto de dígitos distintos de cero.
- `S` contiene el carácter `'`.

El lenguaje puede expresarse como:

```text
L(decimal-constant) = NZ · (D ∪ S·D)*
```

Donde:

- `·` representa concatenación.
- `∪` representa unión.
- `*` representa repetición de cero o más veces.

Por ejemplo:

```text
1
```

se obtiene tomando solamente un elemento de `NZ`.

Mientras que:

```text
123
```

se obtiene como:

```text
1 · 2 · 3
```

Y:

```text
1'234
```

se obtiene como:

```text
1 · '2 · 3 · 4
```

---

## ii. Con Expresiones Regulares

La expresión regular que representa el lenguaje es:

```text
[1-9]([0-9]|'[0-9])*
```

La primera parte:

```text
[1-9]
```

representa el `nonzero-digit` inicial.

La segunda parte:

```text
([0-9]|'[0-9])*
```

permite repetir cero o más veces:

- un dígito, o
- una comilla seguida de un dígito.

Por ejemplo:

```text
123
```

es válido porque:

```text
1 → [1-9]
2 → [0-9]
3 → [0-9]
```

También:

```text
1'234
```

es válido porque:

```text
1  → [1-9]
'2 → '[0-9]
3  → [0-9]
4  → [0-9]
```

---

## iii. Con RegEx

Utilizando la sintaxis habitual de expresiones regulares:

```regex
^[1-9]([0-9]|'[0-9])*$
```

Los caracteres `^` y `$` indican que toda la cadena debe cumplir la expresión.

Por lo tanto:

```text
123
```

coincide con la expresión.

También:

```text
1'234'567
```

coincide con la expresión.

En cambio:

```text
0123
```

no coincide porque el primer carácter debe estar entre `1` y `9`.

Tampoco:

```text
123'
```

porque después de una comilla debe aparecer obligatoriamente un dígito.

---

## iv. Con Gramática Formal

Podemos definir una gramática formal:

```text
G = (Vn, Vt, P, S)
```

### Noterminales

```text
Vn = {S,N,R,D}
```

### Terminales

```text
Vt = {0,1,2,3,4,5,6,7,8,9,'}
```

### Axioma

```text
S
```

### Producciones

```text
P={
   S → N R,
   N → 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9
   R → ε | D R | ' D R
   D → 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9
}
```

Donde `ε` representa la cadena vacía.


### Ejemplo de derivación

Para generar:

```text
123'45
```

podemos realizar la siguiente derivación:

```text
S
→ D R
→ 1 R
→ 1 D R
→ 12 R
→ 12 D R
→ 123 R
→ 123 ' D R
→ 123'4 R
→ 123'4 D R
→ 123'45 R
→ 123'45
```

Por lo tanto:

```text
123'45 ∈ L(decimal-constant)
```

---

## v. Con BNF

La misma gramática puede expresarse utilizando BNF:

```bnf
<decimal-constant> ::= <nonzero-digit> <decimal-rest>

<decimal-rest> ::= <digit> <decimal-rest>
                 | "'" <digit> <decimal-rest>
                 | ""

<nonzero-digit> ::= "1" | "2" | "3" | "4" | "5"
                  | "6" | "7" | "8" | "9"

<digit> ::= "0" | "1" | "2" | "3" | "4"
          | "5" | "6" | "7" | "8" | "9"
```

La producción:

```bnf
<decimal-constant> ::= <nonzero-digit> <decimal-rest>
```

establece que el primer carácter debe ser un dígito distinto de cero.

La producción:

```bnf
<decimal-rest> ::= <digit> <decimal-rest>
                 | "'" <digit> <decimal-rest>
                 | ""
```

permite:

- continuar con un dígito;
- continuar con una comilla seguida de un dígito;
- terminar la constante.

---

## vi. Con Autómata Finito

El lenguaje puede reconocerse mediante un Autómata Finito Determinista (AFD).

### Estados

```text
q0 = estado inicial

q1 = leyendo dígitos

q2 = se acaba de leer una comilla

q3 = estado de error
```

`q1` es un estado de aceptación.

### Transiciones

| Estado | Entrada | Siguiente estado |
|---|---|---|
| q0 | `1-9` | q1 |
| q1 | `0-9` | q1 |
| q1 | `'` | q2 |
| q2 | `0-9` | q1 |
| q0 | cualquier otra | q3 |
| q2 | cualquier otra | q3 |

### Representación

```text
                       1-9
                  ┌───────────┐
                  │           ▼
               ┌─────┐     ┌─────┐
               │ q0  │────>│ q1* │
               └─────┘     └──┬──┘
                               │
                         0-9   │
                               │
                               └──────────┐
                                          │
                                          ▼
                                       ┌─────┐
                                       │ q1* │
                                       └─────┘

               q1
                │
                │ '
                ▼
             ┌─────┐
             │ q2  │
             └──┬──┘
                │
                │ 0-9
                ▼
             ┌─────┐
             │ q1* │
             └─────┘
```

Donde `*` indica un estado de aceptación.

### Ejemplo: `123'456`

El autómata realiza:

```text
q0
 │
 │ '1'
 ▼
q1
 │
 │ '2'
 ▼
q1
 │
 │ '3'
 ▼
q1
 │
 │ "'"
 ▼
q2
 │
 │ '4'
 ▼
q1
 │
 │ '5'
 ▼
q1
 │
 │ '6'
 ▼
q1
```

Al finalizar la entrada, el autómata se encuentra en `q1`, por lo tanto:

```text
123'456 ∈ L(decimal-constant)
```

### Ejemplo inválido: `123'`

```text
q0 → q1 → q1 → q1 → q2
                         │
                         │ EOF
                         ▼
                       error
```

Como después de `'` es obligatorio encontrar un dígito, `123'` no pertenece al lenguaje.
