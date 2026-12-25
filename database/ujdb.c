#include "ujdb.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UJDB_KEY_MAX (1024u * 1024u)
#define UJDB_VALUE_MAX (16u * 1024u * 1024u)

static const unsigned char UJDB_MAGIC[8] = {'U','J','D','B','1','\r','\n',0};

struct UJDB {
    FILE *file;
};

static void put_u32(unsigned char out[4], uint32_t value) {
    out[0] = (unsigned char)(value & 0xffu);
    out[1] = (unsigned char)((value >> 8) & 0xffu);
    out[2] = (unsigned char)((value >> 16) & 0xffu);
    out[3] = (unsigned char)((value >> 24) & 0xffu);
}

static uint32_t get_u32(const unsigned char in[4]) {
    return (uint32_t)in[0] |
           ((uint32_t)in[1] << 8) |
           ((uint32_t)in[2] << 16) |
           ((uint32_t)in[3] << 24);
}

static int write_record(UJDB *db, unsigned char operation,
                        const char *key, const void *value, size_t value_size) {
    size_t key_size;
    unsigned char header[9];

    if (!db || !db->file || !key) return -1;
    key_size = strlen(key);
    if (key_size == 0 || key_size > UJDB_KEY_MAX ||
        value_size > UJDB_VALUE_MAX || (value_size && !value)) return -1;

    header[0] = operation;
    put_u32(header + 1, (uint32_t)key_size);
    put_u32(header + 5, (uint32_t)value_size);

    if (fseek(db->file, 0, SEEK_END) != 0) return -1;
    if (fwrite(header, 1, sizeof header, db->file) != sizeof header) return -1;
    if (fwrite(key, 1, key_size, db->file) != key_size) return -1;
    if (value_size && fwrite(value, 1, value_size, db->file) != value_size) return -1;
    return fflush(db->file) == 0 ? 0 : -1;
}

UJDB *ujdb_open(const char *path) {
    FILE *file;
    unsigned char magic[sizeof UJDB_MAGIC];
    UJDB *db;

    if (!path || !*path) return NULL;
    file = fopen(path, "r+b");
    if (!file) {
        file = fopen(path, "w+b");
        if (!file) return NULL;
        if (fwrite(UJDB_MAGIC, 1, sizeof UJDB_MAGIC, file) != sizeof UJDB_MAGIC ||
            fflush(file) != 0) {
            fclose(file);
            return NULL;
        }
    } else {
        if (fread(magic, 1, sizeof magic, file) != sizeof magic ||
            memcmp(magic, UJDB_MAGIC, sizeof magic) != 0) {
            fclose(file);
            return NULL;
        }
    }

    db = (UJDB *)malloc(sizeof *db);
    if (!db) {
        fclose(file);
        return NULL;
    }
    db->file = file;
    return db;
}

int ujdb_set(UJDB *db, const char *key, const void *value, size_t value_size) {
    return write_record(db, 1, key, value, value_size);
}

int ujdb_delete(UJDB *db, const char *key) {
    return write_record(db, 0, key, NULL, 0);
}

int ujdb_get(UJDB *db, const char *key, void **value, size_t *value_size) {
    size_t wanted_size;
    int found = 0;
    void *latest = NULL;
    size_t latest_size = 0;
    unsigned char header[9];

    if (!db || !db->file || !key || !value || !value_size) return -1;
    *value = NULL;
    *value_size = 0;
    wanted_size = strlen(key);
    if (wanted_size == 0 || wanted_size > UJDB_KEY_MAX) return -1;
    if (fseek(db->file, (long)sizeof UJDB_MAGIC, SEEK_SET) != 0) return -1;

    for (;;) {
        size_t got = fread(header, 1, sizeof header, db->file);
        uint32_t key_size, data_size;
        char *record_key;
        void *record_value = NULL;

        if (got == 0 && feof(db->file)) break;
        if (got != sizeof header) { free(latest); return -1; }

        key_size = get_u32(header + 1);
        data_size = get_u32(header + 5);
        if (key_size == 0 || key_size > UJDB_KEY_MAX ||
            data_size > UJDB_VALUE_MAX || (header[0] != 0 && header[0] != 1)) {
            free(latest);
            return -1;
        }

        record_key = (char *)malloc((size_t)key_size + 1);
        if (!record_key) { free(latest); return -1; }
        if (fread(record_key, 1, key_size, db->file) != key_size) {
            free(record_key); free(latest); return -1;
        }
        record_key[key_size] = '\0';

        if (data_size) {
            record_value = malloc(data_size);
            if (!record_value) { free(record_key); free(latest); return -1; }
            if (fread(record_value, 1, data_size, db->file) != data_size) {
                free(record_key); free(record_value); free(latest); return -1;
            }
        }

        if (strlen(key) == key_size && memcmp(record_key, key, key_size) == 0) {
            free(latest);
            latest = record_value;
            latest_size = data_size;
            found = header[0] == 1;
            if (!found) latest = NULL;
            record_value = NULL;
        }

        free(record_key);
        free(record_value);
    }

    if (ferror(db->file)) { free(latest); return -1; }
    if (found) {
        *value = latest;
        *value_size = latest_size;
        return 1;
    }
    free(latest);
    return 0;
}

int ujdb_close(UJDB *db) {
    int result;
    if (!db) return -1;
    result = fclose(db->file);
    free(db);
    return result == 0 ? 0 : -1;
}
