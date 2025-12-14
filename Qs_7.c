#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Log {
    char bookTitle[50];
    char memberID[20];
    int checkoutTime;
    int returnDueDays;
    int dueDate;
};

int main() {
    int n, more;
    struct Log *logs = NULL;

    printf("Enter number of checkout records: ");
    scanf("%d", &n);

    logs = (struct Log *) malloc(n * sizeof(struct Log));
    if (logs == NULL) return 1;

    for (int i = 0; i < n; i++) {
        printf("Book title: ");
        scanf("%s", logs[i].bookTitle);

        printf("Member ID: ");
        scanf("%s", logs[i].memberID);

        printf("Checkout time (day number): ");
        scanf("%d", &logs[i].checkoutTime);

        printf("Return due days: ");
        scanf("%d", &logs[i].returnDueDays);

        logs[i].dueDate = logs[i].checkoutTime + logs[i].returnDueDays;
    }

    printf("Enter number of additional checkout records: ");
    scanf("%d", &more);

    if (more > 0) {
        int newSize = n + more;
        logs = (struct Log *) realloc(logs, newSize * sizeof(struct Log));
        if (logs == NULL) return 1;

        for (int i = n; i < newSize; i++) {
            printf("Book title: ");
            scanf("%s", logs[i].bookTitle);

            printf("Member ID: ");
            scanf("%s", logs[i].memberID);

            printf("Checkout time (day number): ");
            scanf("%d", &logs[i].checkoutTime);

            printf("Return due days: ");
            scanf("%d", &logs[i].returnDueDays);

            logs[i].dueDate = logs[i].checkoutTime + logs[i].returnDueDays;
        }

        n = newSize;
    }

    FILE *fp = fopen("library_checkout_log.csv", "a");
    if (fp == NULL) {
        free(logs);
        return 1;
    }

    for (int i = 0; i < n; i++)
        fprintf(fp, "Book Name : %s\nMember ID : %s\nCheckout time : %d\nReturn Day : %d\nTotal Days : %d\n",
            logs[i].bookTitle,logs[i].memberID,logs[i].checkoutTime,logs[i].returnDueDays,logs[i].dueDate);
            printf("\n");

    fclose(fp);

    printf("Checkout data saved to library_checkout_log.csv\n");

    free(logs);
    return 0;
}
