#include <stdio.h>
#include <stdlib.h>

int main() {
    int hours, moreHours, threshold;
    int *steps = NULL;

    printf("Enter number of hours to record: ");
    scanf("%d", &hours);

    steps = (int *) malloc(hours * sizeof(int));
    if (steps == NULL) return 1;

    for (int i = 0; i < hours; i++) {
        printf("Steps in hour %d: ", i + 1);
        scanf("%d", (steps + i));
    }

    printf("Enter additional number of hours (0 for none): ");
    scanf("%d", &moreHours);

    if (moreHours > 0) {
        int newSize = hours + moreHours;
        steps = (int *) realloc(steps, newSize * sizeof(int));
        if (steps == NULL) return 1;

        for (int i = hours; i < newSize; i++) {
            printf("Steps in hour %d: ", i + 1);
            scanf("%d", (steps + i));
        }
        hours = newSize;
    }

    int total = 0, maxSteps = *steps;
    for (int i = 0; i < hours; i++) {
        total += *(steps + i);
        if (*(steps + i) > maxSteps)
            maxSteps = *(steps + i);
    }

    printf("Enter threshold to check hours above it: ");
    scanf("%d", &threshold);

    int countAbove = 0;
    for (int i = 0; i < hours; i++) {
        if (*(steps + i) > threshold)
            countAbove++;
    }

    FILE *fp = fopen("fitness_tracker.txt", "w");
    if (fp == NULL) {
        free(steps);
        return 1;
    }

    for (int i = 0; i < hours; i++)
        fprintf(fp, "Hour %d: %d steps\n", i + 1, *(steps + i));

    fprintf(fp, "\nTotal steps: %d\n", total);
    fprintf(fp, "Maximum steps: %d\n", maxSteps);
    fprintf(fp, "Hours above threshold (%d): %d\n", threshold, countAbove);

    fclose(fp);

    printf("\nTotal steps: %d\n", total);
    printf("Maximum steps in an hour: %d\n", maxSteps);
    printf("Hours above %d: %d\n", threshold, countAbove);
    printf("Data saved to fitness_tracker.txt\n");

    free(steps);
    return 0;
}
