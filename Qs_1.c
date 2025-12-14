#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char itemName[100];
    int quantity;
    double unitPrice;
    char customerName[100];
} Order;

int main() {
    Order *orders = NULL;
    int count = 0;
    char choice[4];
    double totalRevenue = 0.0;

    while (1) {
        printf("Add a new order? (yes/no): ");
        if (!fgets(choice, sizeof(choice), stdin)) break;
        if (choice[0]=='n' || choice[0]=='N') break;

        orders = (Order*)realloc(orders, (count + 1) * sizeof(Order));
        if (!orders) {
            printf("Memory allocation failed\n");
            return 1;
        }

        printf("Enter item name: ");
        fgets(orders[count].itemName, sizeof(orders[count].itemName), stdin);
        orders[count].itemName[strcspn(orders[count].itemName, "\n")] = 0;

        printf("Enter quantity: ");
        scanf("%d", &orders[count].quantity);
        printf("Enter unit price: ");
        scanf("%lf", &orders[count].unitPrice);
        getchar();

        printf("Enter customer name: ");
        fgets(orders[count].customerName, sizeof(orders[count].customerName), stdin);
        orders[count].customerName[strcspn(orders[count].customerName, "\n")] = 0;

        totalRevenue += orders[count].quantity * orders[count].unitPrice;
        count++;
    }

    FILE *f = fopen("orders.txt", "w");
    if (!f) {
        printf("Failed to open file for writing\n");
        free(orders);
        return 1;
    }

    fprintf(f, "----- Orders Receipt -----\n\n");
    for (int i = 0; i < count; i++) {
        fprintf(f, "Order #%d\n", i+1);
        fprintf(f, "Customer: %s\n", orders[i].customerName);
        fprintf(f, "Item: %s\n", orders[i].itemName);
        fprintf(f, "Quantity: %d\n", orders[i].quantity);
        fprintf(f, "Unit Price: %.2f\n", orders[i].unitPrice);
        fprintf(f, "Line Total: %.2f\n\n", orders[i].quantity * orders[i].unitPrice);
    }
    fprintf(f, "Total Revenue: %.2f\n", totalRevenue);
    fclose(f);

    printf("Saved %d orders to orders.txt. Total Revenue: %.2f\n", count, totalRevenue);
    free(orders);
    return 0;
}
