#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Med {
    char name[50];
    int qty;
    float price;
};

int main() {
    int n, choice;
    struct Med *inv = NULL;

    printf("Enter initial number of medicines: ");
    scanf("%d", &n);

    inv = (struct Med *) malloc(n * sizeof(struct Med));
    if (inv == NULL) return 1;

    for (int i = 0; i < n; i++) {
        printf("Medicine name: ");
        scanf("%s", inv[i].name);
        printf("Quantity: ");
        scanf("%d", &inv[i].qty);
        printf("Unit price: ");
        scanf("%f", &inv[i].price);
    }

    do {
        printf("\n1. Add medicine\n2. Remove medicine\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            n++;
            inv = (struct Med *) realloc(inv, n * sizeof(struct Med));
            if (inv == NULL) return 1;

            printf("Medicine name: ");
            scanf("%s", inv[n - 1].name);
            printf("Quantity: ");
            scanf("%d", &inv[n - 1].qty);
            printf("Unit price: ");
            scanf("%f", &inv[n - 1].price);
        }

        else if (choice == 2) {
            if (n == 0) continue;
            int idx;
            printf("Enter index to remove (1 to %d): ", n);
            scanf("%d", &idx);
            idx--;

            if (idx >= 0 && idx < n) {
                for (int i = idx; i < n - 1; i++)
                    inv[i] = inv[i + 1];

                n--;
                inv = (struct Med *) realloc(inv, n * sizeof(struct Med));
                if (n > 0 && inv == NULL) return 1;
            }
        }

    } while (choice != 3);

    float totalValue = 0;
    for (int i = 0; i < n; i++)
        totalValue += inv[i].qty * inv[i].price;

    FILE *fp = fopen("medicine_inventory.txt", "w");
    if (fp == NULL) {
        free(inv);
        return 1;
    }

    for (int i = 0; i < n; i++)
        fprintf(fp, "Medicine name : %s\nQuantity : %d\nUnit price : %.2f\n\n", inv[i].name, inv[i].qty, inv[i].price);
        

    fprintf(fp, "\nTotal Inventory Value: %.2f\n", totalValue);

    fprintf(fp, "\nLow Stock (qty < 5):\n");
    for (int i = 0; i < n; i++)
        if (inv[i].qty < 5)
            fprintf(fp, "%s (qty: %d)\n", inv[i].name, inv[i].qty);

    fclose(fp);
    free(inv);

    return 0;
}
