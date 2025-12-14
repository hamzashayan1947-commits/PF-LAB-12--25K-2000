#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, more;
    float rate;
    float *durations = NULL;

    printf("Enter number of initial rentals: ");
    scanf("%d", &n);

    durations = (float *) malloc(n * sizeof(float));
    if (durations == NULL) return 1;

    for (int i = 0; i < n; i++) {
        printf("Rental duration for customer %d: ", i + 1);
        scanf("%f", durations + i);
    }

    printf("Enter number of additional rentals: ");
    scanf("%d", &more);

    if (more > 0) {
        int newSize = n + more;
        durations = (float *) realloc(durations, newSize * sizeof(float));
        if (durations == NULL) return 1;

        for (int i = n; i < newSize; i++) {
            printf("Rental duration for customer %d: ", i + 1);
            scanf("%f", durations + i);
        }

        n = newSize;
    }

    float total = 0, max = *durations;
    for (int i = 0; i < n; i++) {
        total += *(durations + i);
        if (*(durations + i) > max)
            max = *(durations + i);
    }

    printf("Enter rental rate (cost per hour/day): ");
    scanf("%f", &rate);

    FILE *fp = fopen("Rental_Invoices.txt", "w");
    if (fp == NULL) {
        free(durations);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        float cost = (*(durations + i)) * rate;
        fprintf(fp, "Customer %d | Duration: %.2f | Cost: %.2f\n",
                i + 1, *(durations + i), cost);
    }

    fprintf(fp, "\nTotal Rental Time Today: %.2f\n", total);
    fprintf(fp, "Longest Rental Duration: %.2f\n", max);

    fclose(fp);

    printf("Invoices saved to Rental_Invoices.txt\n");

    free(durations);
    return 0;
}
