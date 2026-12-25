# UJAVA

**UJAVA 0.2 MVP** — an original educational programming-language implementation written in C.

UJAVA has its own source syntax, compiler (**UJAVAC**), bytecode format (**UJBC**) and virtual machine (**UJVM**). It does not use Java, javac or the JVM.

## Implemented features

- Compile `.uj` source files into `.ujc` bytecode.
- Execute bytecode with the standalone UJVM.
- `int`, `double`, `string`, and `bool` declarations.
- Numeric and string literals, variables, parentheses, and `+ - * /`.
- `print(expression);`, assignment, and `//` line comments.
- Optional `class Main { static void main() { ... } }` wrapper.

This is an MVP, not a finished general-purpose language. Conditionals, loops, user-defined functions, arrays, objects, imports, strict static typing, and a full standard library are not implemented yet. Declared types are currently syntactic labels; the VM stores numeric or string values dynamically.

## Build from source

Requires GCC or Clang and Make.

```sh
make
make run-example
```

Windows: install MSYS2 UCRT64 with GCC and Make, then run the commands in its UCRT64 terminal.

## Compile and run

```sh
build/ujavac examples/hello.uj build/hello.ujc
build/ujvm build/hello.ujc
```

## Download binaries

See [GitHub Releases](https://github.com/shinsoobum2014-dev/ujava/releases). Pushing a version tag (for example `v0.2.0`) or manually running the release workflow builds Windows, Linux and macOS packages and attaches them to a GitHub Release.

## Documentation

- [Language specification](docs/LANGUAGE_SPEC.md)
- [Bytecode specification](docs/BYTECODE.md)
- [Contributing](CONTRIBUTING.md)

## License

MIT. See [LICENSE](LICENSE).
