#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int totalRecursive(int *arr, int i, int n) {
    if (i == n) return 0;
    return arr[i] + totalRecursive(arr, i + 1, n);
}

int main() {
    int gates, more;
    int *att = NULL;

    printf("Enter number of gates: ");
    scanf("%d", &gates);

    att = (int *) malloc(gates * sizeof(int));
    if (att == NULL) return 1;
    for (int i = 0; i < gates; i++) {
        printf("Headcount for gate %d: ", i + 1);
        scanf("%d", att + i);
    }

    printf("Add more gates: ");
    scanf("%d", &more);
    if (more > 0) {
        int newSize = gates + more;
        att = (int *) realloc(att, newSize * sizeof(int));
        if (att == NULL) return 1;

        for (int i = gates; i < newSize; i++) {
            printf("Headcount for gate %d: ", i + 1);
            scanf("%d", att + i);
        }

        gates = newSize;
    }
    int total = totalRecursive(att, 0, gates);
    int max = *att;
    int maxGate = 1;
    for (int i = 1; i < gates; i++) {
        if (*(att + i) > max) {
            max = *(att + i);
            maxGate = i + 1;
        }
    }

    FILE *fp = fopen("attendance.txt", "w");
    if (fp == NULL) {
        free(att);
        return 1;
    }

    time_t now = time(NULL);
    fprintf(fp, "Timestamp: %s\n", ctime(&now));

    for (int i = 0; i < gates; i++)
        fprintf(fp, "Gate %d: %d\n", i + 1, *(att + i));

    fprintf(fp, "\nTotal Attendance: %d\n", total);
    fprintf(fp, "Gate With Highest Attendance: %d (%d people)\n", maxGate, max);

    fclose(fp);

    printf("Data saved to attendance.txt\n");

    free(att);
    return 0;
}
