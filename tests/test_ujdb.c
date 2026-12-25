#include "../database/ujdb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition, message) do { \
    if (!(condition)) { fprintf(stderr, "FAIL: %s\\n", message); return 1; } \
} while (0)

int main(void) {
    const char *path = "build/ujdb-test.ujdb";
    UJDB *db;
    void *value = NULL;
    size_t value_size = 0;

    remove(path);
    db = ujdb_open(path);
    CHECK(db != NULL, "database opens");

    CHECK(ujdb_set(db, "language", "UJAVA", 5) == 0, "insert");
    CHECK(ujdb_get(db, "language", &value, &value_size) == 1, "read inserted value");
    CHECK(value_size == 5 && memcmp(value, "UJAVA", 5) == 0, "read value matches");
    free(value);

    CHECK(ujdb_set(db, "language", "UJAVA 0.3", 9) == 0, "update");
    CHECK(ujdb_get(db, "language", &value, &value_size) == 1, "read updated value");
    CHECK(value_size == 9 && memcmp(value, "UJAVA 0.3", 9) == 0, "updated value matches");
    free(value);

    CHECK(ujdb_delete(db, "language") == 0, "delete");
    CHECK(ujdb_get(db, "language", &value, &value_size) == 0, "deleted key is absent");
    CHECK(ujdb_get(db, "missing", &value, &value_size) == 0, "missing key is absent");
    CHECK(ujdb_close(db) == 0, "close");

    db = ujdb_open(path);
    CHECK(db != NULL, "reopen database");
    CHECK(ujdb_set(db, "persistent", "yes", 3) == 0, "write persistent value");
    CHECK(ujdb_close(db) == 0, "close reopened database");

    db = ujdb_open(path);
    CHECK(db != NULL, "open persisted database");
    CHECK(ujdb_get(db, "persistent", &value, &value_size) == 1, "persisted value exists");
    CHECK(value_size == 3 && memcmp(value, "yes", 3) == 0, "persisted value matches");
    free(value);
    CHECK(ujdb_close(db) == 0, "final close");

    puts("UJDB tests passed.");
    return 0;
}
