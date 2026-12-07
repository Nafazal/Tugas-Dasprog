#include <stdio.h>

#define N 12

int main(void)
{
    int code[N];
    int i, sum_odd = 0, sum_even = 0;
    int step1, step2, check;

    printf("Masukkan 12 digit barcode (pisahkan dengan spasi): ");
    for (i = 0; i < N; i++) {
        if (scanf("%d", &code[i]) != 1 || code[i] < 0 || code[i] > 9) {
            printf("Input tidak valid: tiap elemen harus digit 0-9.\n");
            return 1;
        }
    }

    /* Posisi ganjil (1,3,...,11) = indeks 0,2,...,10 */
    for (i = 0; i < 11; i += 2)
        sum_odd += code[i];

    /* Posisi genap (2,4,...,10) = indeks 1,3,...,9 */
    for (i = 1; i < 11; i += 2)
        sum_even += code[i];

    step1 = sum_odd * 3;
    step2 = step1 + sum_even;

    if (step2 % 10 == 0)
        check = 0;
    else
        check = 10 - (step2 % 10);

    printf("\nHasil langkah 1 (jumlah digit ganjil x 3): %d\n", step1);
    printf("Hasil langkah 2 (langkah 1 + jumlah digit genap): %d\n", step2);
    printf("Check digit hasil hitung: %d\n\n", check);

    for (i = 0; i < N; i++)
        printf("%d ", code[i]);

    if (check == code[N - 1])
        printf("- validated\n");
    else
        printf("- error in barcode\n");

    return 0;
}