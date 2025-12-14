#include <stdio.h>
#include <stdlib.h>

float calculateBill(int units)
{
    float bill = 0.0;

    if (units <= 100)
        bill = units * 3.0;
    else if (units <= 300)
        bill = 100 * 3.0 + (units - 100) * 5.0;
    else
        bill = 100 * 3.0 + 200 * 5.0 + (units - 300) * 8.0;

    return bill;
}

int main()
{
    int *units = NULL;
    int days = 0;
    int choice;

    while (1)
    {
        printf("\n1. Add a day's consumption\n");
        printf("2. Compute bill\n");
        printf("3. Save bill summary to file\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            days++;
            units = realloc(units, days * sizeof(int));

            printf("Enter units consumed for day %d: ", days);
            scanf("%d", &units[days - 1]);
        }

        else if (choice == 2)
        {
            if (days == 0)
            {
                printf("No data available.\n");
                continue;
            }

            int total = 0;
            for (int i = 0; i < days; i++)
                total += units[i];

            float avg = total / (float)days;
            float bill = calculateBill(total);

            printf("\n--- Bill Summary ---\n");
            printf("Total Days: %d\n", days);
            printf("Total Units: %d\n", total);
            printf("Average Units/Day: %.2f\n", avg);
            printf("Bill Amount: %.2f\n", bill);
        }

        else if (choice == 3)
        {
            if (days == 0)
            {
                printf("No data to save.\n");
                continue;
            }

            FILE *f = fopen("bill_summary.txt", "w");
            if (!f)
            {
                printf("Error opening file.\n");
                continue;
            }

            int total = 0;
            for (int i = 0; i < days; i++)
                total += units[i];

            float avg = total / (float)days;
            float bill = calculateBill(total);

            fprintf(f, "---- Electricity Bill Summary ----\n");
            fprintf(f, "Total Days Recorded: %d\n", days);
            fprintf(f, "Total Units Consumed: %d\n", total);
            fprintf(f, "Average Units Per Day: %.2f\n", avg);
            fprintf(f, "Bill Amount: %.2f\n", bill);

            fclose(f);
            printf("Bill summary saved to bill_summary.txt\n");
        }

        else if (choice == 4)
        {
            break;
        }
    }

    free(units);
    return 0;
}