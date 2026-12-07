#include <stdio.h>
#include <stdlib.h>

#define MAX_DEGREE 8

void get_poly(double coeff[], int *degreep);
double eval_poly(const double coeff[], int degree, double x);

int main(void)
{
    double coeff[MAX_DEGREE + 1];
    int degree, i;
    double x;
    char again;

    get_poly(coeff, &degree);

    printf("\np(x) = ");
    for (i = 0; i <= degree; i++) {
        printf("%+g", coeff[i]);
        if (i > 0) printf("x^%d", i);
        printf(" ");
    }
    printf("\n");

    do {
        printf("\nMasukkan nilai x: ");
        if (scanf("%lf", &x) != 1) {
            printf("Input tidak valid.\n");
            return 1;
        }
        printf("p(%g) = %g\n", x, eval_poly(coeff, degree, x));

        printf("Evaluasi lagi? (y/n): ");
        scanf(" %c", &again);
    } while (again == 'y' || again == 'Y');

    return 0;
}

/* Mengisi koefisien a0..an dan mengatur derajat. an harus tidak nol. */
void get_poly(double coeff[], int *degreep)
{
    int n, i;

    do {
        printf("Masukkan derajat polinomial (0-%d): ", MAX_DEGREE);
        if (scanf("%d", &n) != 1) {
            printf("Input tidak valid.\n");
            exit(1);
        }
    } while (n < 0 || n > MAX_DEGREE);

    for (i = 0; i <= n; i++) {
        do {
            printf("Masukkan koefisien a%d: ", i);
            if (scanf("%lf", &coeff[i]) != 1) {
                printf("Input tidak valid.\n");
                exit(1);
            }
            if (i == n && coeff[i] == 0.0)
                printf("Koefisien a%d tidak boleh 0.\n", n);
        } while (i == n && coeff[i] == 0.0);
    }

    *degreep = n;
}

/* Evaluasi dengan metode Horner */
double eval_poly(const double coeff[], int degree, double x)
{
    double result = coeff[degree];
    int i;

    for (i = degree - 1; i >= 0; i--)
        result = result * x + coeff[i];

    return result;
}