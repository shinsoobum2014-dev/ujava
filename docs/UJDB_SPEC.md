# UJDB 0.1 Embedded Database Design

UJDB is the planned native database system for UJAVA. The first implementation is a small embedded key-value storage engine written in C. It does not depend on Java, a JVM, or an external database server.

## Current prototype

The C API is in `database/ujdb.h`:

- `ujdb_open(path)`: create or open a database file.
- `ujdb_set(db, key, value, size)`: append a value or replacement.
- `ujdb_get(db, key, &value, &size)`: read the latest value; caller frees the returned allocation.
- `ujdb_delete(db, key)`: append a deletion marker.
- `ujdb_close(db)`: close the file.

The prototype supports persistent CRUD for byte-string values. It is an append-only log: updates and deletes append records. Deleted and replaced records are not compacted yet.

## File format

The file begins with the 8-byte signature `UJDB1\\r\\n\\0`. Each record contains:

1. Operation byte: 1 = set, 0 = delete.
2. Key length: unsigned 32-bit little-endian integer.
3. Value length: unsigned 32-bit little-endian integer.
4. Key bytes (UTF-8 recommended; keys are treated as byte strings).
5. Value bytes.

Current safety limits are 1 MiB per key and 16 MiB per value. The reader rejects malformed or truncated records.

## Planned embedded database features

- Typed tables and columns
- Schema definitions and constraints
- SQL-like UJQL parser
- SELECT, INSERT, UPDATE, DELETE
- Primary and foreign keys
- Indexes and query planning
- Transactions and crash recovery
- Compaction and integrity checking
- Backup and restore
- Access controls and encryption

These are planned features, not part of the current prototype.

## Planned server database

UJDB Server will be a separate client/server service with a documented wire protocol, authentication, permissions, concurrent clients, connection pooling, and network transport security. It is not implemented by the embedded prototype.

## Stability

UJDB 0.1 is experimental. Do not use it for important or production data. The on-disk format and C API may change before UJAVA 1.0.
