/*
 * UJVM - tiny UJAVA virtual machine.
 * Bytecode: "UJC", version byte 1, then PRINT(0x01)+NUL string, HALT(0xFF).
 */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: ujvm <program.ujc>\n");
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) { perror(argv[1]); return EXIT_FAILURE; }

    unsigned char header[4];
    if (fread(header, 1, sizeof header, file) != sizeof header ||
        header[0] != 'U' || header[1] != 'J' || header[2] != 'C' || header[3] != 1) {
        fprintf(stderr, "ujvm: invalid or unsupported bytecode file\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    int running = 1;
    while (running) {
        int opcode = fgetc(file);
        if (opcode == EOF) {
            fprintf(stderr, "ujvm: unexpected end of bytecode\n");
            fclose(file);
            return EXIT_FAILURE;
        }

        switch (opcode) {
            case 0x01: { /* PRINT */
                int ch;
                while ((ch = fgetc(file)) != EOF && ch != 0) putchar(ch);
                if (ch == EOF) {
                    fprintf(stderr, "\nujvm: unterminated string in bytecode\n");
                    fclose(file);
                    return EXIT_FAILURE;
                }
                putchar('\n');
                break;
            }
            case 0xFF: /* HALT */
                running = 0;
                break;
            default:
                fprintf(stderr, "ujvm: unknown opcode 0x%02X\n", opcode);
                fclose(file);
                return EXIT_FAILURE;
        }
    }

    fclose(file);
    return EXIT_SUCCESS;
}
