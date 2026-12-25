# UJBC 1 Bytecode

UJBC is a line-oriented text bytecode format emitted by UJAVAC and consumed by UJVM. Each file begins with `UJBC 1`.

| Instruction | Effect |
|---|---|
| `PUSH_NUM n` | Push a numeric value |
| `PUSH_STR hex` | Decode hexadecimal UTF-8 bytes and push a string |
| `LOAD name` | Push a variable value |
| `STORE name` | Pop and store a variable |
| `ADD`, `SUB`, `MUL`, `DIV` | Pop two numbers, calculate, and push result |
| `PRINT` | Pop and print a value |
| `HALT` | Stop execution |

The operand stack is bounded, and the VM reports malformed instructions, undefined variables, stack errors and division by zero. UJBC 1 is an early development format and may change before a stable release.
