#ifndef UJDB_H
#define UJDB_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct UJDB UJDB;

/* Open or create an embedded UJDB file. Returns NULL on failure. */
UJDB *ujdb_open(const char *path);

/* Store or replace a value. Returns 0 on success, -1 on failure. */
int ujdb_set(UJDB *db, const char *key, const void *value, size_t value_size);

/*
 * Read a value. Returns 1 when found, 0 when absent, and -1 on error.
 * On success, *value is allocated by UJDB; the caller must free(*value).
 */
int ujdb_get(UJDB *db, const char *key, void **value, size_t *value_size);

/* Delete a key. Returns 0 on success, -1 on failure. */
int ujdb_delete(UJDB *db, const char *key);

/* Close the database. Returns 0 on success, -1 on failure. */
int ujdb_close(UJDB *db);

#ifdef __cplusplus
}
#endif

#endif
