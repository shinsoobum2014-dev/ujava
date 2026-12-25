# UJAVA

UJAVA is an experimental programming language project implemented from scratch in C.

- Source extension: `.uj`
- Bytecode extension: `.ujc`
- Compiler: `ujavac`
- Virtual machine: `ujvm`
- Current version: **0.1 (early prototype)**

## Current scope

The first prototype is intentionally small. It aims to support a simple `print("Hello, UJAVA!");` statement, compile it into UJAVA bytecode, and execute that bytecode with the UJAVA virtual machine.

UJAVA does **not** use Java, javac, or the JVM.

## Project status

This is an educational prototype, not a production-ready language. The syntax and bytecode format may change.

## Build

A C compiler such as GCC is required. Build instructions will be added as the compiler and VM are implemented.

## Example

```uj
print("Hello, UJAVA!");
```

## License

MIT. See [LICENSE](LICENSE).
