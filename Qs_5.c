#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

struct Student {
    char studentName[50];
    char rollNumber[20];
    int seatNumber;
};

int validateRoll(char *str, int i) {
    if (str[i] == '\0') return 1;
    if (!isalnum(str[i])) return 0;
    return validateRoll(str, i + 1);
}

int main() {
    int n, more;
    struct Student *list = NULL;

    printf("Enter number of students: ");
    scanf("%d", &n);

    list = (struct Student *) malloc(n * sizeof(struct Student));
    if (list == NULL) return 1;

    for (int i = 0; i < n; i++) {
        printf("Enter student name: ");
        scanf("%s", list[i].studentName);

        do {
            printf("Enter roll number: ");
            scanf("%s", list[i].rollNumber);
        } while (!validateRoll(list[i].rollNumber, 0));

        printf("Enter seat number: ");
        scanf("%d", &list[i].seatNumber);
    }

    printf("Enter number of additional students: ");
    scanf("%d", &more);

    if (more > 0) {
        int newSize = n + more;
        list = (struct Student *) realloc(list, newSize * sizeof(struct Student));
        if (list == NULL) return 1;

        for (int i = n; i < newSize; i++) {
            printf("Enter student name: ");
            scanf("%s", list[i].studentName);

            do {
                printf("Enter roll number: ");
                scanf("%s", list[i].rollNumber);
            } while (!validateRoll(list[i].rollNumber, 0));

            printf("Enter seat number: ");
            scanf("%d", &list[i].seatNumber);
        }
        n = newSize;
    }

    FILE *fp = fopen("seating.txt", "w");
    if (fp == NULL) {
        free(list);
        return 1;
    }

    for (int i = 0; i < n; i++)
        fprintf(fp, "Name: %s | Roll: %s | Seat: %d\n",
                list[i].studentName, list[i].rollNumber, list[i].seatNumber);

    fclose(fp);

    printf("Seating plan saved to seating.txt\n");

    free(list);
    return 0;
}
