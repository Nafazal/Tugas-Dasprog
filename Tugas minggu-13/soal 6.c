#include <stdio.h>
#include <math.h>

/* Nomor 6: tabel pembayaran hipotek untuk berbagai suku bunga dan durasi */

/* payment = iP / (1 - (1+i)^-n) */
static double monthly_payment(double principal, double annual_rate_percent, int years)
{
    int n = years * 12;
    double i = annual_rate_percent / 100.0 / 12.0;

    if (i == 0.0)               /* bunga 0%: hindari pembagian dengan nol */
        return principal / n;

    return (i * principal) / (1.0 - pow(1.0 + i, -n));
}

int main(void)
{
    const int durations[3] = {20, 25, 30};
    const char *out_name = "mortgage_table.txt";
    double loan;
    int min_rate, max_rate;

    printf("Masukkan jumlah pinjaman: ");
    if (scanf("%lf", &loan) != 1 || loan <= 0) {
        fprintf(stderr, "Error: jumlah pinjaman tidak valid\n");
        return 1;
    }

    printf("Masukkan suku bunga minimum (persen bulat): ");
    if (scanf("%d", &min_rate) != 1 || min_rate < 0) {
        fprintf(stderr, "Error: suku bunga minimum tidak valid\n");
        return 1;
    }

    printf("Masukkan suku bunga maksimum (persen bulat): ");
    if (scanf("%d", &max_rate) != 1 || max_rate < min_rate) {
        fprintf(stderr, "Error: suku bunga maksimum tidak valid (harus >= minimum)\n");
        return 1;
    }

    FILE *out = fopen(out_name, "w");
    if (out == NULL) {
        fprintf(stderr, "Error: tidak bisa membuat file '%s'\n", out_name);
        return 1;
    }

    fprintf(out, "Loan Amount: $%.2f\n", loan);
    fprintf(out, "%-10s %-10s %-14s %-14s\n", "Interest", "Duration", "Monthly", "Total");
    fprintf(out, "%-10s %-10s %-14s %-14s\n", "Rate", "(years)", "Payment", "Payment");

    /* pakai penghitung bulat agar tidak ada penumpukan error floating point */
    int steps = (max_rate - min_rate) * 4;
    for (int k = 0; k <= steps; k++) {
        double rate = min_rate + k * 0.25;
        for (int d = 0; d < 3; d++) {
            double monthly = monthly_payment(loan, rate, durations[d]);
            double total = monthly * durations[d] * 12;
            fprintf(out, "%-10.2f %-10d %-14.2f %-14.2f\n",
                    rate, durations[d], monthly, total);
        }
    }

    fclose(out);
    printf("Tabel ditulis ke '%s'\n", out_name);
    return 0;
}