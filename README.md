# UJAVA

**UJAVA 0.2 MVP** — an original educational programming-language implementation written in C.

UJAVA has its own source syntax, compiler (**UJAVAC**), bytecode format (**UJBC**) and virtual machine (**UJVM**). It does not use Java, javac or the JVM.

## Implemented language features

- Compile `.uj` source files into `.ujc` bytecode.
- Execute bytecode with the standalone UJVM.
- `int`, `double`, `string`, and `bool` declarations.
- Numeric and string literals, variables, parentheses, and `+ - * /`.
- `print(expression);`, assignment, and `//` line comments.
- Optional `class Main { static void main() { ... } }` wrapper.

This is an MVP, not a finished general-purpose language. Conditionals, loops, user-defined functions, arrays, objects, imports, strict static typing, and a full standard library are not implemented yet.

## UJDB embedded database prototype

UJDB is the first native database component, written in C without Java or an external database server.

Current prototype:
- Persistent key/value storage in a local `.ujdb` file.
- Insert and replace values with `ujdb_set`.
- Read values with `ujdb_get`.
- Delete keys with `ujdb_delete`.
- Reopen a file and read previously stored data.

UJDB 0.1 is an experimental append-only key/value engine. SQL tables, UJQL, indexes, transactions, compaction, encryption, and the network database server are planned, not implemented.

Build and test it:

```sh
make
make test
make run-ujdb-demo
```

The C API is in `database/ujdb.h`.

## UJAVA web platform plan

UJWEB is planned as a full-stack framework for frontend pages, backend HTTP handling, REST APIs, and database access. The web framework and its command-line tools are not implemented yet. See [UJWEB specification](docs/UJWEB_SPEC.md).

## Build from source

Requires GCC or Clang and Make.

```sh
make
make run-example
```

Windows: install MSYS2 UCRT64 with GCC and Make, then run the commands in its UCRT64 terminal.

## Compile and run UJAVA

```sh
build/ujavac examples/hello.uj build/hello.ujc
build/ujvm build/hello.ujc
```

## Project plans and specifications

- [Official roadmap, 30 libraries, and 100 planned features](docs/ROADMAP.md)
- [Standard library catalog](docs/STANDARD_LIBRARY.md)
- [UJDB specification](docs/UJDB_SPEC.md)
- [UJWEB full-stack specification](docs/UJWEB_SPEC.md)
- [Language specification](docs/LANGUAGE_SPEC.md)
- [Bytecode specification](docs/BYTECODE.md)
- [Contributing](CONTRIBUTING.md)

## Download binaries

See [GitHub Releases](https://github.com/shinsoobum2014-dev/ujava/releases). Release automation is configured, but downloadable binaries should only be considered available when a successful release is visible there.

## License

MIT. See [LICENSE](LICENSE).
