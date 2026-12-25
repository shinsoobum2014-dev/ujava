# UJAVA

**UJAVA 0.2 MVP** — an original, educational programming-language implementation written in C.

UJAVA has its own source syntax, compiler (**UJAVAC**), textual bytecode format (**UJBC**) and virtual machine (**UJVM**). It does not use Java, javac, the JVM, or another language runtime.

## Features in 0.2

- Compile `.uj` source files into `.ujc` bytecode.
- Execute bytecode with the standalone UJVM.
- `int`, `double`, `string`, and `bool` declarations.
- Numeric literals, string literals, variables, parentheses and `+ - * /`.
- `print(expression);`, variable assignment, and line comments beginning with `//`.
- Class-shaped entry-point wrapper is accepted: `class Main { static void main() { ... } }`.

This is an MVP, not a finished general-purpose language. Control flow, functions, arrays, objects, imports, a garbage collector and a stable ABI are not implemented yet. The current implementation evaluates expressions as numbers or strings; declared types are currently syntactic labels rather than strict static type checks.

## Build from source

Requires GCC or Clang and Make.

```sh
make
make run-example
```

Windows users can use MSYS2 UCRT64 with GCC and Make, then run the same commands in the UCRT64 terminal.

## Run your own program

```sh
build/ujavac examples/hello.uj build/hello.ujc
build/ujvm build/hello.ujc
```

On Windows, executables are named `ujavac.exe` and `ujvm.exe`.

## Download compiled binaries

Open the [Releases page](https://github.com/shinsoobum2014-dev/ujava/releases). Pushing a version tag such as `v0.2.0` triggers GitHub Actions to build Windows, Linux and macOS packages and publish them as release assets.

## Documentation

- [Language specification](docs/LANGUAGE_SPEC.md)
- [Bytecode specification](docs/BYTECODE.md)
- [Contributing](CONTRIBUTING.md)

## License

MIT — see [LICENSE](LICENSE).
