#include <stdio.h>
#include <stdlib.h>

#define MAX_SITES 10

/* Tipe struct sesuai soal */
typedef struct {
    int site_id_num;   /* ID site, 4 digit */
    int wind_speed;    /* knot */
    int day_of_month;
    int temperature;   /* derajat C */
} measured_data_t;

/* Ringkasan per site */
typedef struct {
    int site_id_num;
    int min_temp;
    int max_temp;
    int wind_sum;
    int count;
} site_summary_t;

int main(int argc, char *argv[])
{
    const char *filename = (argc > 1) ? argv[1] : "data.txt";
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: tidak bisa membuka file '%s'\n", filename);
        return 1;
    }

    site_summary_t sites[MAX_SITES];
    int n_sites = 0;
    measured_data_t rec;

    /* Format tiap baris: ID  Day  WindSpeed  Temperature */
    while (fscanf(fp, "%d %d %d %d",
                  &rec.site_id_num, &rec.day_of_month,
                  &rec.wind_speed, &rec.temperature) == 4) {

        /* cari site yang sudah tercatat */
        int idx = -1;
        for (int i = 0; i < n_sites; i++) {
            if (sites[i].site_id_num == rec.site_id_num) {
                idx = i;
                break;
            }
        }

        /* site baru */
        if (idx == -1) {
            if (n_sites >= MAX_SITES) {
                fprintf(stderr, "Error: jumlah site melebihi %d\n", MAX_SITES);
                fclose(fp);
                return 1;
            }
            idx = n_sites++;
            sites[idx].site_id_num = rec.site_id_num;
            sites[idx].min_temp = rec.temperature;
            sites[idx].max_temp = rec.temperature;
            sites[idx].wind_sum = 0;
            sites[idx].count = 0;
        }

        if (rec.temperature < sites[idx].min_temp) sites[idx].min_temp = rec.temperature;
        if (rec.temperature > sites[idx].max_temp) sites[idx].max_temp = rec.temperature;
        sites[idx].wind_sum += rec.wind_speed;
        sites[idx].count++;
    }
    fclose(fp);

    if (n_sites == 0) {
        fprintf(stderr, "Error: tidak ada data yang terbaca\n");
        return 1;
    }

    /* Cari variasi suhu terbesar dan rata-rata angin tertinggi */
    int max_var = -1;
    double max_avg = -1.0;
    printf("%-8s %-10s %-10s %-10s %-12s\n",
           "Site", "Min Temp", "Max Temp", "Variasi", "Avg Wind");
    for (int i = 0; i < n_sites; i++) {
        int var = sites[i].max_temp - sites[i].min_temp;
        double avg = (double)sites[i].wind_sum / sites[i].count;
        printf("%-8d %-10d %-10d %-10d %-12.2f\n",
               sites[i].site_id_num, sites[i].min_temp, sites[i].max_temp, var, avg);
        if (var > max_var) max_var = var;
        if (avg > max_avg) max_avg = avg;
    }

    /* Cetak semua site yang sama-sama terbesar (menangani seri) */
    printf("\nSite dengan variasi suhu terbesar (%d deg C):", max_var);
    for (int i = 0; i < n_sites; i++) {
        if (sites[i].max_temp - sites[i].min_temp == max_var)
            printf(" %d", sites[i].site_id_num);
    }

    printf("\nSite dengan rata-rata kecepatan angin tertinggi (%.2f knot):", max_avg);
    for (int i = 0; i < n_sites; i++) {
        if ((double)sites[i].wind_sum / sites[i].count == max_avg)
            printf(" %d", sites[i].site_id_num);
    }
    printf("\n");

    return 0;
}