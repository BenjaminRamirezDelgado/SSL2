# Biblioteca String

Sea `Char` el conjunto de caracteres representables por `char`.

Sea `String = { s in Char* / existe n >= 0 tal que s[n] = '\0' }`.

Las operaciones se especifican sobre la cadena logica previa al caracter nulo.

## IsEmpty

`IsEmpty: String -> Bool`

`IsEmpty(s) = true <=> |s| = 0`

## GetLength

`GetLength: String -> N0`

`GetLength(s) = |s|`

## AreEqual

`AreEqual: String x String -> Bool`

`AreEqual(a, b) = true <=> |a| = |b| y para todo i, 0 <= i < |a|: a[i] = b[i]`

## AreDecimalDigits

`AreDecimalDigits: String -> Bool`

`AreDecimalDigits(s) = true <=> |s| > 0 y para todo c en s: '0' <= c <= '9'`

## Contains

`Contains: String x Char -> Bool`

`Contains(s, c) = true <=> existe i, 0 <= i < |s|: s[i] = c`

## ToInteger

`ToInteger: D+ -> Z`, donde `D = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'}`

`ToInteger(d0...dn) = sumatoria desde i = 0 hasta n de valor(di) * 10^(n-i)`

Precondicion: la cadena pertenece a `D+`.

## StartsWith

`StartsWith: String x String -> Bool`

`StartsWith(s, p) = true <=> |p| <= |s| y para todo i, 0 <= i < |p|: s[i] = p[i]`

## Concatenate

`Concatenate: String x String -> String`

`Concatenate(a, b) = c`, donde `|c| = |a| + |b|`, `c[i] = a[i]` si `i < |a|`, y `c[i] = b[i - |a|]` si `|a| <= i < |c|`.

## Power

`Power: String x N0 -> String`

`Power(s, n) = s^n`

Casos:

`Power(s, 0) = ""`

`Power(s, n + 1) = Concatenate(s, Power(s, n))`

## Duplicate

`Duplicate: String -> String`

`Duplicate(s) = Concatenate(s, "")`
