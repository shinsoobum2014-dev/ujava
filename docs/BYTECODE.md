# UJAVA bytecode format (version 1)

All values are bytes. Multi-byte numeric values are not used yet.

| Value | Meaning |
|---|---|
| `UJC\x01` | Four-byte file header and format version |
| `0x01` | PRINT: read bytes through the next NUL byte and print them |
| `0xFF` | HALT: stop execution |

A program consists of the header, zero or more PRINT instructions, and one HALT instruction.

This format is an experimental implementation detail and may change.
