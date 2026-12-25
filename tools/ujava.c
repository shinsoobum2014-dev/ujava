#include "../database/ujdb.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(void) {
    puts("UJAVA command-line tools (experimental)");
    puts("  ujava --version");
    puts("  ujava db set <file.ujdb> <key> <value>");
    puts("  ujava db get <file.ujdb> <key>");
    puts("  ujava db delete <file.ujdb> <key>");
    puts("  ujava web create <project-name>");
}

static int create_file(const char *path, const char *content) {
    FILE *file = fopen(path, "wb");
    size_t size = strlen(content);
    if (!file) return -1;
    if (fwrite(content, 1, size, file) != size) {
        fclose(file);
        return -1;
    }
    return fclose(file) == 0 ? 0 : -1;
}

static int web_create(const char *name) {
    char path[512];
    const char *html = "<!doctype html>\n<html lang=\"en\">\n<head>\n"
        "  <meta charset=\"utf-8\">\n  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n"
        "  <title>UJAVA Website</title>\n  <link rel=\"stylesheet\" href=\"style.css\">\n"
        "</head>\n<body>\n  <main><h1>Hello, UJAVA!</h1><p>Your website project is ready.</p></main>\n"
        "  <script src=\"script.js\"></script>\n</body>\n</html>\n";
    const char *css = "body { font-family: system-ui, sans-serif; margin: 3rem; line-height: 1.5; }\n"
        "main { max-width: 48rem; margin: auto; }\n";
    const char *js = "console.log('Hello from your UJAVA website project!');\n";
    const char *uj = "// UJAVA web backend entry point (UJWEB runtime is planned, not available yet).\n"
        "class Main {\n    static void main() {\n        print(\"UJWEB runtime is not implemented yet.\");\n    }\n}\n";

    if (!name || !*name || strchr(name, '/') || strchr(name, '\\\\')) {
        fprintf(stderr, "Invalid project name.\n");
        return 1;
    }
    if (snprintf(path, sizeof path, "%s", name) >= (int)sizeof path) return 1;
    if (strlen(name) > 400) return 1;
#ifdef _WIN32
    if (_mkdir(path) != 0) {
#else
    if (mkdir(path, 0755) != 0) {
#endif
        perror("Could not create project directory");
        return 1;
    }
    {
        char file[640];
        snprintf(file, sizeof file, "%s/index.html", name);
#ifdef _WIN32
        if (_mkdir(path) == 0) { /* directory already exists; ignore */ }
#endif
        /* Create public asset folder. */
        snprintf(file, sizeof file, "%s/public", name);
#ifdef _WIN32
        if (_mkdir(file) != 0) { perror("Could not create public folder"); return 1; }
#else
        if (mkdir(file, 0755) != 0) { perror("Could not create public folder"); return 1; }
#endif
        snprintf(file, sizeof file, "%s/public/index.html", name);
        if (create_file(file, html) != 0) return 1;
        snprintf(file, sizeof file, "%s/public/style.css", name);
        if (create_file(file, css) != 0) return 1;
        snprintf(file, sizeof file, "%s/public/script.js", name);
        if (create_file(file, js) != 0) return 1;
        snprintf(file, sizeof file, "%s/Main.uj", name);
        if (create_file(file, uj) != 0) return 1;
        snprintf(file, sizeof file, "%s/README.md", name);
        if (create_file(file, "# UJAVA website project\n\nStatic starter files are in public/. The UJWEB server/runtime is planned and is not yet implemented.\n") != 0) return 1;
    }
    printf("Created UJAVA web project: %s\n", name);
    puts("Open the public/ folder contents to edit your HTML, CSS, and JavaScript.");
    puts("Note: UJWEB backend serving is not implemented in this version.");
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 2 && (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0)) {
        puts("UJAVA CLI 0.3-dev");
        return 0;
    }
    if (argc >= 2 && strcmp(argv[1], "db") == 0) {
        UJDB *db;
        if (argc == 6 && strcmp(argv[2], "set") == 0) {
            db = ujdb_open(argv[3]);
            if (!db) { fprintf(stderr, "Cannot open database.\n"); return 1; }
            if (ujdb_set(db, argv[4], argv[5], strlen(argv[5])) != 0) {
                fprintf(stderr, "Database write failed.\n"); ujdb_close(db); return 1;
            }
            return ujdb_close(db) == 0 ? 0 : 1;
        }
        if (argc == 5 && strcmp(argv[2], "get") == 0) {
            void *value = NULL;
            size_t size = 0;
            int found;
            db = ujdb_open(argv[3]);
            if (!db) { fprintf(stderr, "Cannot open database.\n"); return 1; }
            found = ujdb_get(db, argv[4], &value, &size);
            if (found == 1) {
                if (size && fwrite(value, 1, size, stdout) != size) { free(value); ujdb_close(db); return 1; }
                putchar('\n');
                free(value);
            } else if (found == 0) {
                fprintf(stderr, "Key not found.\n"); ujdb_close(db); return 2;
            } else {
                fprintf(stderr, "Database read failed.\n"); ujdb_close(db); return 1;
            }
            return ujdb_close(db) == 0 ? 0 : 1;
        }
        if (argc == 5 && strcmp(argv[2], "delete") == 0) {
            int result;
            db = ujdb_open(argv[3]);
            if (!db) { fprintf(stderr, "Cannot open database.\n"); return 1; }
            result = ujdb_delete(db, argv[4]);
            if (ujdb_close(db) != 0) return 1;
            return result == 0 ? 0 : 1;
        }
    }
    if (argc == 4 && strcmp(argv[1], "web") == 0 && strcmp(argv[2], "create") == 0)
        return web_create(argv[3]);
    usage();
    return 1;
}
