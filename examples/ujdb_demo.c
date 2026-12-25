#include "../database/ujdb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    UJDB *db = ujdb_open("build/example.ujdb");
    void *value = NULL;
    size_t size = 0;

    if (!db) {
        fprintf(stderr, "Could not open UJDB file.\n");
        return 1;
    }

    if (ujdb_set(db, "company", "URACLE", 6) != 0) {
        fprintf(stderr, "Could not write database value.\n");
        ujdb_close(db);
        return 1;
    }

    if (ujdb_get(db, "company", &value, &size) == 1) {
        printf("%.*s\n", (int)size, (const char *)value);
        free(value);
    }

    return ujdb_close(db) == 0 ? 0 : 1;
}
