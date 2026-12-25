# UJAVA 0.2 MVP Language Specification

## File and entry point

Source files use `.uj`. The optional Java-like wrapper is accepted for familiarity, but it is only syntax; no Java toolchain is used.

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

## Supported statements

- Variable declaration: `int|double|string|bool name = expression;`
- Assignment: `name = expression;`
- Output: `print(expression);`
- Nested braces are accepted as statement grouping.
- Empty statement: `;`
- Line comment: `// comment`

## Expressions

- Numeric literals: integers and decimal numbers.
- String literals: double quoted; `\\n`, `\\t`, and escaped characters are recognized.
- Boolean literals: `true` and `false` (represented as numeric 1 and 0).
- Variable references.
- Parentheses.
- Operators: unary `-`, multiplication/division, addition/subtraction, with standard precedence.

Arithmetic is numeric only. String concatenation and strict type checking are not supported in this MVP. Division by zero is a runtime error.

## Not implemented yet

Conditionals, loops, user-defined functions, classes/objects, arrays, exceptions, modules, static type checking, and a standard library beyond `print`.
