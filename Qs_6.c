#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, more, threshold;
    float *temp = NULL;

    printf("Enter number of temperature readings: ");
    scanf("%d", &n);

    temp = (float *) malloc(n * sizeof(float));
    if (temp == NULL) return 1;

    for (int i = 0; i < n; i++) {
        printf("Reading %d: ", i + 1);
        scanf("%f", temp + i);
    }

    printf("Enter number of additional readings: ");
    scanf("%d", &more);

    if (more > 0) {
        int newSize = n + more;
        temp = (float *) realloc(temp, newSize * sizeof(float));
        if (temp == NULL) return 1;

        for (int i = n; i < newSize; i++) {
            printf("Reading %d: ", i + 1);
            scanf("%f", temp + i);
        }
        n = newSize;
    }

    float maxT = *temp, minT = *temp;
    for (int i = 0; i < n; i++) {
        if (*(temp + i) > maxT) maxT = *(temp + i);
        if (*(temp + i) < minT) minT = *(temp + i);
    }

    printf("Enter alert threshold: ");
    scanf("%d", &threshold);

    int countAlert = 0;
    for (int i = 0; i < n; i++) {
        if (*(temp + i) > threshold) countAlert++;
    }

    FILE *fp = fopen("temperature_summary.txt", "w");
    if (fp == NULL) {
        free(temp);
        return 1;
    }

    fprintf(fp, "Temperature Summary Report\n\n");
    for (int i = 0; i < n; i++)
        fprintf(fp, "Reading %d: %.2f\n", i + 1, *(temp + i));

    fprintf(fp, "\nHighest Temperature: %.2f\n", maxT);
    fprintf(fp, "Lowest Temperature: %.2f\n", minT);
    fprintf(fp, "Readings Above Threshold (%d): %d\n", threshold, countAlert);

    fclose(fp);

    printf("temperature_summary.txt created\n");

    free(temp);
    return 0;
}
