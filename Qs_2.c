#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int isOccupied;
    char patientName[100];
    int daysAdmitted;
} Bed;

int countOccupiedRecursive(Bed *beds, int n, int idx) {
    if (idx >= n) return 0;
    return beds[idx].isOccupied + countOccupiedRecursive(beds, n, idx+1);
}

int main() {
    int wardsCount;
    printf("Enter number of wards: ");
    scanf("%d", &wardsCount);
    getchar();

    Bed **wards = (Bed**)malloc(wardsCount * sizeof(Bed*));
    int *bedsInWard = (int*)malloc(wardsCount * sizeof(int));
    for (int i = 0; i < wardsCount; i++) {
        printf("Enter number of beds in ward %d: ", i+1);
        scanf("%d", &bedsInWard[i]);
        getchar();
        wards[i] = (Bed*)malloc(bedsInWard[i] * sizeof(Bed));
        for (int j = 0; j < bedsInWard[i]; j++) {
            wards[i][j].isOccupied = 0;
            wards[i][j].patientName[0] = '\0';
            wards[i][j].daysAdmitted = 0;
        }
    }

    while (1) {
        printf("\n1 Mark occupied\n2 Free bed\n3 Count occupied (recursion)\n4 Save state\n5 Load state\n6 Exit\nChoose: ");
        int choice;
        if (scanf("%d", &choice) != 1) break;
        getchar();
        if (choice == 1) {
            int w,b;
            printf("Ward number (1-%d): ", wardsCount);
            scanf("%d", &w); getchar();
            if (w < 1 || w > wardsCount) { printf("Invalid ward\n"); continue; }
            printf("Bed number (1-%d): ", bedsInWard[w-1]);
            scanf("%d", &b); getchar();
            if (b < 1 || b > bedsInWard[w-1]) { printf("Invalid bed\n"); continue; }
            if (wards[w-1][b-1].isOccupied) { printf("Already occupied\n"); continue; }
            printf("Patient name: ");
            fgets(wards[w-1][b-1].patientName, sizeof(wards[w-1][b-1].patientName), stdin);
            wards[w-1][b-1].patientName[strcspn(wards[w-1][b-1].patientName, "\n")] = 0;
            printf("Days admitted: ");
            scanf("%d", &wards[w-1][b-1].daysAdmitted);
            getchar();
            wards[w-1][b-1].isOccupied = 1;
            printf("Bed marked occupied\n");
        } else if (choice == 2) {
            int w,b;
            printf("Ward number (1-%d): ", wardsCount);
            scanf("%d", &w); getchar();
            printf("Bed number (1-%d): ", bedsInWard[w-1]);
            scanf("%d", &b); getchar();
            if (wards[w-1][b-1].isOccupied) {
                wards[w-1][b-1].isOccupied = 0;
                wards[w-1][b-1].patientName[0] = '\0';
                wards[w-1][b-1].daysAdmitted = 0;
                printf("Bed freed\n");
            } else printf("Bed already free\n");
        } else if (choice == 3) {
            int w;
            printf("Ward number (1-%d): ", wardsCount);
            scanf("%d", &w); getchar();
            int occ = countOccupiedRecursive(wards[w-1], bedsInWard[w-1], 0);
            printf("Occupied beds in ward %d: %d\n", w, occ);
        } else if (choice == 4) {
            FILE *f = fopen("wards_state.txt", "w");
            if (!f) { printf("Cannot open file\n"); continue; }
            fprintf(f, "%d\n", wardsCount);
            for (int i = 0; i < wardsCount; i++) {
                fprintf(f, "%d\n", bedsInWard[i]);
                for (int j = 0; j < bedsInWard[i]; j++) {
                    fprintf(f, "%d\n%s\n%d\n", wards[i][j].isOccupied, wards[i][j].patientName, wards[i][j].daysAdmitted);
                }
            }
            fclose(f);
            printf("State saved to wards_state.txt\n");
        } else if (choice == 5) {
            FILE *f = fopen("wards_state.txt", "r");
            if (!f) { printf("No saved state found\n"); continue; }
            int fileW;
            if (fscanf(f, "%d\n", &fileW) != 1) { fclose(f); printf("File format error\n"); continue; }
            if (fileW != wardsCount) {
                printf("Saved file has different number of wards. Skipping load.\n");
                fclose(f);
                continue;
            }
            for (int i = 0; i < wardsCount; i++) {
                int nb;
                if (fscanf(f, "%d\n", &nb) != 1) { break; }
                if (nb != bedsInWard[i]) {
                    printf("Bed counts differ for ward %d. Skipping load for that ward.\n", i+1);
                    for (int skip = 0; skip < nb*3; skip++) {
                        char tmp[200];
                        fgets(tmp, sizeof(tmp), f);
                    }
                    continue;
                }
                for (int j = 0; j < bedsInWard[i]; j++) {
                    int occ;
                    char name[100];
                    int days;
                    if (fscanf(f, "%d\n", &occ) != 1) break;
                    fgets(name, sizeof(name), f);
                    name[strcspn(name, "\n")] = 0;
                    if (fscanf(f, "%d\n", &days) != 1) break;
                    wards[i][j].isOccupied = occ;
                    strcpy(wards[i][j].patientName, name);
                    wards[i][j].daysAdmitted = days;
                }
            }
            fclose(f);
            printf("Load complete (where possible)\n");
        } else if (choice == 6) {
            break;
        } else {
            printf("Invalid choice\n");
        }
    }

    for (int i = 0; i < wardsCount; i++) free(wards[i]);
    free(wards);
    free(bedsInWard);
    return 0;
}
