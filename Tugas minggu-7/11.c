#include <stdio.h>

/* Menggabungkan a[] (na elemen) dan b[] (nb elemen), keduanya terurut naik
   dan tanpa duplikat, ke out[] terurut naik tanpa duplikat.
   out harus berukuran minimal na + nb.
   Mengembalikan jumlah elemen di out. */
int merge(const double a[], int na, const double b[], int nb, double out[])
{
    int i = 0, j = 0, k = 0;

    while (i < na && j < nb) {
        if (a[i] < b[j]) {
            out[k++] = a[i++];
        } else if (a[i] > b[j]) {
            out[k++] = b[j++];
        } else {              /* sama: ambil satu, maju di kedua array */
            out[k++] = a[i];
            i++;
            j++;
        }
    }

    /* Salin sisa dari array yang belum habis */
    while (i < na)
        out[k++] = a[i++];
    while (j < nb)
        out[k++] = b[j++];

    return k;
}

static void print_array(const char *label, const double arr[], int n)
{
    int i;
    printf("%s: ", label);
    for (i = 0; i < n; i++)
        printf("%.1f ", arr[i]);
    printf("\n");
}

static void run_test(const char *title, const double a[], int na,
                     const double b[], int nb)
{
    double result[50];
    int n = merge(a, na, b, nb, result);

    printf("%s\n", title);
    print_array("  Array 1", a, na);
    print_array("  Array 2", b, nb);
    print_array("  Hasil  ", result, n);
    printf("\n");
}

int main(void)
{
    /* Kasus 1: array pertama habis lebih dulu */
    double a1[] = {1.5, 2.5, 3.5};
    double b1[] = {2.5, 4.0, 5.5, 7.0};

    /* Kasus 2: array kedua habis lebih dulu (sesuai gambar) */
    double a2[] = {-10.5, -1.8, 3.5, 6.3, 7.2};
    double b2[] = {-1.8, 3.1, 6.3};

    /* Kasus 3: kedua array habis bersamaan (berakhir di 9.0) */
    double a3[] = {1.0, 3.0, 5.0, 9.0};
    double b3[] = {2.0, 5.0, 9.0};

    run_test("Kasus 1: array pertama habis duluan", a1, 3, b1, 4);
    run_test("Kasus 2: array kedua habis duluan", a2, 5, b2, 3);
    run_test("Kasus 3: habis bersamaan", a3, 4, b3, 3);

    return 0;
}