#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024

/* Mode 1: tulis semua huruf kapital dari file input ke file output */
static int write_uppercase(FILE *in, FILE *out)
{
    int ch, count = 0;
    while ((ch = fgetc(in)) != EOF) {
        if (isupper(ch)) {
            fputc(ch, out);
            count++;
        }
    }
    fputc('\n', out);
    return count;
}

/* Mode 2: tulis semua baris yang diawali huruf 'A' */
static int write_lines_starting_with_a(FILE *in, FILE *out)
{
    char line[MAX_LINE];
    int count = 0;
    while (fgets(line, sizeof(line), in) != NULL) {
        if (line[0] == 'A') {
            fputs(line, out);
            /* jaga-jaga jika baris terakhir tidak diakhiri newline */
            if (strchr(line, '\n') == NULL)
                fputc('\n', out);
            count++;
        }
    }
    return count;
}

int main(int argc, char *argv[])
{
    const char *in_name  = (argc > 1) ? argv[1] : "input5.txt";
    const char *out_name = (argc > 2) ? argv[2] : "output5.txt";
    int choice;

    printf("Pilih mode:\n");
    printf("  1. Tulis semua huruf kapital ke file output\n");
    printf("  2. Tulis semua baris yang diawali huruf 'A' ke file output\n");
    printf("Pilihan: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        fprintf(stderr, "Error: pilihan tidak valid (harus 1 atau 2)\n");
        return 1;
    }

    FILE *in = fopen(in_name, "r");
    if (in == NULL) {
        fprintf(stderr, "Error: tidak bisa membuka file input '%s'\n", in_name);
        return 1;
    }

    FILE *out = fopen(out_name, "w");
    if (out == NULL) {
        fprintf(stderr, "Error: tidak bisa membuat file output '%s'\n", out_name);
        fclose(in);
        return 1;
    }

    int count;
    if (choice == 1) {
        count = write_uppercase(in, out);
        printf("Selesai: %d huruf kapital ditulis ke '%s'\n", count, out_name);
    } else {
        count = write_lines_starting_with_a(in, out);
        printf("Selesai: %d baris berawalan 'A' ditulis ke '%s'\n", count, out_name);
    }

    fclose(in);
    fclose(out);
    return 0;
}