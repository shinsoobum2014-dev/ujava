/*
 * UJAVAC - tiny first-stage UJAVA compiler.
 * UJAVA 0.1 supports: print("text");
 * Output format: one PRINT instruction followed by a NUL-terminated string.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LINE_SIZE 4096

static void fail(const char *message) {
    fprintf(stderr, "ujavac: %s\n", message);
    exit(EXIT_FAILURE);
}

static char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    char *end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1])) *--end = '\0';
    return s;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: ujavac <input.uj> <output.ujc>\n");
        return EXIT_FAILURE;
    }

    FILE *in = fopen(argv[1], "r");
    if (!in) { perror(argv[1]); return EXIT_FAILURE; }
    FILE *out = fopen(argv[2], "wb");
    if (!out) { perror(argv[2]); fclose(in); return EXIT_FAILURE; }

    const unsigned char header[4] = {'U','J','C',1};
    if (fwrite(header, 1, sizeof header, out) != sizeof header)
        fail("could not write bytecode header");

    char line[LINE_SIZE];
    int instructions = 0;
    while (fgets(line, sizeof line, in)) {
        char *p = trim(line);
        if (*p == '\0' || strncmp(p, "//", 2) == 0) continue;

        const char *prefix = "print(";
        size_t prefix_len = strlen(prefix);
        size_t len = strlen(p);
        if (strncmp(p, prefix, prefix_len) != 0 || len < prefix_len + 3 ||
            p[len - 2] != ')' || p[len - 1] != ';') {
            fail("unsupported syntax; expected print(\"text\");");
        }

        char *arg = p + prefix_len;
        if (*arg != '"') fail("print argument must be a string literal");
        char *closing = strrchr(arg + 1, '"');
        if (!closing || closing[1] != ')' || closing[2] != ';' || closing[3] != '\0')
            fail("malformed print statement");

        *closing = '\0';
        unsigned char opcode = 0x01; /* PRINT */
        if (fwrite(&opcode, 1, 1, out) != 1 ||
            fwrite(arg + 1, 1, strlen(arg + 1) + 1, out) != strlen(arg + 1) + 1)
            fail("could not write bytecode");
        instructions++;
    }

    unsigned char halt = 0xFF;
    if (fwrite(&halt, 1, 1, out) != 1) fail("could not finish bytecode");
    fclose(in);
    if (fclose(out) != 0) fail("could not close output file");

    printf("UJAVAC: compiled %d instruction(s) -> %s\n", instructions, argv[2]);
    return EXIT_SUCCESS;
}
