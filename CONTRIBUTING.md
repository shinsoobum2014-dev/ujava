# Contributing

1. Open an issue describing the feature or bug.
2. Keep compiler and VM code portable C11.
3. Add or update a `.uj` example for syntax changes.
4. Run `make clean && make && make run-example` before submitting.
5. Document bytecode changes in `docs/BYTECODE.md`.

Keep UJAVA independent of Java, javac and the JVM.
