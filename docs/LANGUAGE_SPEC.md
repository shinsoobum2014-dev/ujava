# UJAVA language specification — 0.1 draft

## Overview

UJAVA is an experimental language implemented in C. It does not depend on Java, the JVM, or javac.

## File format

- Source files: `.uj`
- Compiled bytecode: `.ujc`

## Supported syntax

The first prototype supports one statement:

```uj
print("Hello, UJAVA!");
```

Blank lines and lines beginning with `//` are ignored.

## Current limitations

- One statement per line.
- Only double-quoted strings.
- No escape sequences yet.
- No variables, expressions, classes, functions, or control flow yet.
- The compiler currently performs basic syntax checks only.

## Planned evolution

1. Lexer and token definitions.
2. Parser and syntax tree.
3. Variables and primitive types.
4. Expressions and control flow.
5. Functions and classes.
6. Standard library and improved diagnostics.
