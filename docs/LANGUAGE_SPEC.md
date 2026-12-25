# UJAVA 0.2 MVP Language Specification

## Program structure

Source files use `.uj`. A class-shaped entry point is optional syntax for familiarity; it is not Java and does not use Java tooling.

```uj
class Main {
  static void main() {
    int count = 40 + 2;
    string title = "UJAVA";
    bool enabled = true;
    print(title);
    print(count);
    print(enabled);
  }
}
```

## Statements

- Declaration: `int|double|string|bool name = expression;`
- Assignment: `name = expression;`
- Output: `print(expression);`
- Braces group statements.
- Empty statement: `;`
- Line comments begin with `//`.

## Expressions

- Integer and decimal numeric literals.
- Double-quoted strings; `\\n`, `\\t` and escaped characters are recognized.
- Boolean literals `true` and `false` (represented as numeric 1 and 0).
- Variable references and parentheses.
- Unary minus, multiplication/division, addition/subtraction with normal precedence.

Arithmetic is numeric only. String concatenation and strict type checking are not supported. Division by zero is a runtime error.

## Not implemented in 0.2

Conditionals, loops, functions, object-oriented classes, arrays, exceptions, modules, static type checking, and a standard library beyond `print`.
