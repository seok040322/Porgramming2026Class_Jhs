#include <math.h>
#include <stdio.h>


void get_min_max(double arr[6], int n, double *min_val, double *max_val) {
    double copy[6];
    double temp;
    int i, j;

    for (i = 0; i < n; i++) {
        copy[i] = arr[i];
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (copy[j] > copy[j + 1]) {
                temp = copy[j];
                copy[j] = copy[j + 1];
                copy[j + 1] = temp;
            }
        }
    }

    *min_val = copy[0];
    *max_val = copy[n - 1];
}

int main() {
    double egt1[6] = {625.2, 638.0, 619.5, 641.8, 632.4, 628.9};
    double egt2[6] = {640.5, 652.8, 648.2, 659.7, 645.1, 650.3};
    double egt3[6] = {610.0, 624.5, 615.8, 634.6, 612.3, 629.5};

    double *dEgt[3] = {egt1, egt2, egt3};
    const char *eng_name[3] = {"ENG-A", "ENG-B", "ENG-C"};

    int i, j;
    int best_idx = 0;
    double best_range = -1.0;

    printf("%-8s %6s %6s %6s %6s %6s %6s %7s %7s %7s\n",
           "Engine", "T1", "T2", "T3", "T4", "T5", "T6", "Min", "Max", "Range");

    for (i = 0; i < 3; i++) {
        double min_v, max_v, range_v;

        get_min_max(dEgt[i], 6, &min_v, &max_v);
        range_v = max_v - min_v;

        if (range_v > best_range) {
            best_range = range_v;
            best_idx = i;
        }

        printf("%-8s", eng_name[i]);
        for (j = 0; j < 6; j++) {
            printf(" %6.1f", dEgt[i][j]);
        }
        printf(" %7.1f %7.1f %7.1f\n", min_v, max_v, range_v);
    }

    printf("\nLargest Variation : %s (%.1f C)\n", eng_name[best_idx], best_range);

    return 0;
}