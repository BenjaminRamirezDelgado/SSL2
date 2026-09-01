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


# Formalización del lenguaje `dados`

Definimos el lenguaje `dados` como el conjunto de cadenas formadas por uno o más símbolos de dados:

```text
⚀ ⚁ ⚂ ⚃ ⚄ ⚅
```

Cada símbolo representa un valor:

```text
⚀ = 1
⚁ = 2
⚂ = 3
⚃ = 4
⚄ = 5
⚅ = 6
```

Por lo tanto, algunos ejemplos de cadenas pertenecientes al lenguaje son:

```text
⚀
⚁
⚂⚄
⚀⚁⚅
⚅⚅⚅
```

Mientras que no pertenecen:

```text
ε
123
⚀A
⚀⚀A
```

donde `ε` representa la cadena vacía.

---

## i. Por comprensión utilizando operaciones de strings y de conjuntos

Definimos el alfabeto:

```text
Σ = {⚀, ⚁, ⚂, ⚃, ⚄, ⚅}
```

El lenguaje `L(dados)` está formado por todas las cadenas no vacías cuyos caracteres pertenecen al conjunto de dados:

```text
L(dados) = { w ∈ Σ* | |w| ≥ 1 }
```

Es decir:

> Una cadena pertenece a `L(dados)` si está formada exclusivamente por símbolos de dados y contiene al menos uno.

Por ejemplo:

```text
⚀ ∈ L(dados)
⚂⚄ ∈ L(dados)
⚀⚁⚅ ∈ L(dados)
```

Mientras que:

```text
ε ∉ L(dados)
⚀A ∉ L(dados)
123 ∉ L(dados)
```

---

## ii. Con Expresiones Regulares

La expresión regular formal que representa el lenguaje es:

```text
(⚀ | ⚁ | ⚂ | ⚃ | ⚄ | ⚅)+
```

El operador `+` indica una o más apariciones de cualquiera de los seis símbolos.

---

## iii. Con RegEx

Utilizando la sintaxis habitual de expresiones regulares:

```regex
^(⚀|⚁|⚂|⚃|⚄|⚅)+$
```

Los caracteres `^` y `$` indican que toda la cadena debe pertenecer al lenguaje.

Por ejemplo:

```text
⚀⚂⚅
```

coincide con la expresión.

En cambio:

```text
⚀⚂A
```

no coincide porque `A` no es un símbolo de dado.

La cadena vacía tampoco coincide porque se requiere al menos un dado.

---

## iv. Con Gramática Formal

Podemos definir una gramática formal:

```text
G = (V, Σ, P, S)
```

### Variables

```text
V = {S, D, R}
```

### Terminales

```text
Σ = {⚀, ⚁, ⚂, ⚃, ⚄, ⚅}
```

### Símbolo inicial

```text
S
```

### Producciones

```text
S → D R

R → ε
  | D R

D → ⚀ | ⚁ | ⚂ | ⚃ | ⚄ | ⚅
```

Donde `ε` representa la cadena vacía.

La producción:

```text
S → D R
```

garantiza que la cadena tenga al menos un dado.

La producción:

```text
R → D R
```

permite agregar más dados.

La producción:

```text
R → ε
```

permite finalizar la cadena.

### Ejemplo de derivación

Para generar:

```text
⚀⚂⚅
```

podemos realizar:

```text
S
→ D R
→ ⚀ R
→ ⚀ D R
→ ⚀⚂ R
→ ⚀⚂ D R
→ ⚀⚂⚅ R
→ ⚀⚂⚅
```

Por lo tanto:

```text
⚀⚂⚅ ∈ L(dados)
```

---

## v. Con BNF

La misma gramática puede expresarse utilizando BNF:

```bnf
<dados> ::= <dado> <resto>

<resto> ::= <dado> <resto>
          | ""

<dado> ::= "⚀"
         | "⚁"
         | "⚂"
         | "⚃"
         | "⚄"
         | "⚅"
```

La producción:

```bnf
<dados> ::= <dado> <resto>
```

establece que debe existir al menos un dado.

La producción:

```bnf
<resto> ::= <dado> <resto> | ""
```

permite continuar agregando dados o terminar.

---

## vi. Con Autómata Finito

El lenguaje puede reconocerse mediante un Autómata Finito Determinista (AFD).

### Estados

```text
q0 = estado inicial
q1 = estado de aceptación
q2 = estado de error
```

### Transiciones

| Estado | Entrada                | Estado siguiente |
| ------ | ---------------------- | ---------------- |
| q0     | ⚀, ⚁, ⚂, ⚃, ⚄, ⚅       | q1               |
| q1     | ⚀, ⚁, ⚂, ⚃, ⚄, ⚅       | q1               |
| q0     | cualquier otra entrada | q2               |
| q1     | cualquier otra entrada | q2               |

`q1` es un estado de aceptación.

### Representación

```text
                         ⚀ ⚁ ⚂ ⚃ ⚄ ⚅
                    ┌────────────────────┐
                    │                    ▼
                  ┌─────┐             ┌─────┐
        inicio →  │ q0  │────────────>│ q1* │
                  └─────┘             └──┬──┘
                                         │
                                         │ ⚀ ⚁ ⚂ ⚃ ⚄ ⚅
                                         │
                                         └──────────┐
                                                    │
                                                    ▼
                                                   q1*
```

Donde `*` indica un estado de aceptación.

### Ejemplo: `⚀⚂⚅`

El autómata realiza:

```text
q0
 │
 │ ⚀
 ▼
q1
 │
 │ ⚂
 ▼
q1
 │
 │ ⚅
 ▼
q1
```

Al finalizar la entrada, el autómata se encuentra en `q1`, que es un estado de aceptación.

Por lo tanto:

```text
⚀⚂⚅ ∈ L(dados)
```

### Ejemplo inválido: `⚀⚂A`

```text
q0
 │
 │ ⚀
 ▼
q1
 │
 │ ⚂
 ▼
q1
 │
 │ A
 ▼
q2
```

Como `q2` no es un estado de aceptación:

```text
⚀⚂A ∉ L(dados)
```

