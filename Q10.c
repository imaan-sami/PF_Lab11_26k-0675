#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int sameName(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

int findMedicine(Medicine *arr, int n, const char *name) {
    int i;
    for (i = 0; i < n; i++)
        if (sameName(arr[i].medicineName, name))
            return i;
    return -1;
}

void showAll(Medicine *arr, int n) {
    int i;
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    printf("\n%-20s %-8s %-10s %-8s %-8s\n", "Name", "Qty", "Price", "Reorder", "Expiry");
    for (i = 0; i < n; i++)
        printf("%-20s %-8d %-10.2f %-8d %02d/%d\n", arr[i].medicineName, arr[i].quantityAvailable,
               arr[i].unitPrice, arr[i].reorderLevel, arr[i].expiry.month, arr[i].expiry.year);
}

int main() {
    Medicine *arr = (Medicine *)malloc(1 * sizeof(Medicine));
    int n = 0, choice, i, idx, qty, nowMonths, medMonths, found;
    int curMonth, curYear;
    char name[40];
    float total, bestValue;

    if (arr == NULL) return 1;

    do {
        printf("\n1. Add medicine\n2. Remove medicine\n3. Sell\n4. Restock\n5. Search\n"
               "6. Stock value, low stock, top value\n7. Expiry check\n8. Show all\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Name: ");
            scanf(" %39[^\n]", name);
            if (findMedicine(arr, n, name) != -1) {
                printf("This medicine already exists.\n");
            } else {
                Medicine *tmp = (Medicine *)realloc(arr, (n + 1) * sizeof(Medicine));
                if (tmp == NULL) {
                    printf("No memory!\n");
                } else {
                    arr = tmp;
                    strcpy(arr[n].medicineName, name);
                    printf("Quantity: ");
                    scanf("%d", &arr[n].quantityAvailable);
                    printf("Unit price: ");
                    scanf("%f", &arr[n].unitPrice);
                    printf("Reorder level: ");
                    scanf("%d", &arr[n].reorderLevel);
                    printf("Expiry (month year): ");
                    scanf("%d %d", &arr[n].expiry.month, &arr[n].expiry.year);
                    n++;
                    printf("Added.\n");
                }
            }
        }
        else if (choice == 2) {
            printf("Name to remove: ");
            scanf(" %39[^\n]", name);
            idx = findMedicine(arr, n, name);
            if (idx == -1) {
                printf("Not found.\n");
            } else {
                for (i = idx; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                if (n > 0) {
                    Medicine *tmp = (Medicine *)realloc(arr, n * sizeof(Medicine));
                    if (tmp != NULL) arr = tmp;
                }
                printf("Removed.\n");
            }
        }
        else if (choice == 3) {
            printf("Name to sell: ");
            scanf(" %39[^\n]", name);
            idx = findMedicine(arr, n, name);
            if (idx == -1) {
                printf("Not found.\n");
            } else {
                printf("Quantity to sell: ");
                scanf("%d", &qty);
                if (qty <= 0) {
                    printf("Invalid quantity.\n");
                } else if (qty > arr[idx].quantityAvailable) {
                    printf("Rejected: only %d in stock.\n", arr[idx].quantityAvailable);
                } else {
                    arr[idx].quantityAvailable -= qty;
                    printf("Bill: Rs. %.2f\n", qty * arr[idx].unitPrice);
                }
            }
        }
        else if (choice == 4) {
            printf("Name to restock: ");
            scanf(" %39[^\n]", name);
            idx = findMedicine(arr, n, name);
            if (idx == -1) {
                printf("Not found.\n");
            } else {
                printf("Quantity to add: ");
                scanf("%d", &qty);
                if (qty > 0) {
                    arr[idx].quantityAvailable += qty;
                    printf("Stock is now %d.\n", arr[idx].quantityAvailable);
                } else {
                    printf("Invalid quantity.\n");
                }
            }
        }
        else if (choice == 5) {
            printf("Name to search: ");
            scanf(" %39[^\n]", name);
            idx = findMedicine(arr, n, name);
            if (idx == -1)
                printf("Not found.\n");
            else
                printf("%s | Qty: %d | Price: %.2f | Reorder: %d | Expiry: %02d/%d\n",
                       arr[idx].medicineName, arr[idx].quantityAvailable, arr[idx].unitPrice,
                       arr[idx].reorderLevel, arr[idx].expiry.month, arr[idx].expiry.year);
        }
        else if (choice == 6) {
            if (n == 0) {
                printf("Inventory is empty.\n");
                continue;
            }
            total = 0;
            idx = 0;
            bestValue = -1;
            for (i = 0; i < n; i++) {
                float value = arr[i].quantityAvailable * arr[i].unitPrice;
                total += value;
                if (value > bestValue) {
                    bestValue = value;
                    idx = i;
                }
            }
            printf("Total inventory value: Rs. %.2f\n", total);
            printf("Highest stock value: %s (Rs. %.2f)\n", arr[idx].medicineName, bestValue);

            found = 0;
            for (i = 0; i < n; i++) {
                if (arr[i].quantityAvailable < arr[i].reorderLevel) {
                    printf("LOW STOCK: %s (%d left, reorder level %d)\n",
                           arr[i].medicineName, arr[i].quantityAvailable, arr[i].reorderLevel);
                    found = 1;
                }
            }
            if (!found) printf("No low stock medicines.\n");
        }
        else if (choice == 7) {
            printf("Current month and year: ");
            scanf("%d %d", &curMonth, &curYear);
            nowMonths = curYear * 12 + curMonth;
            found = 0;
            for (i = 0; i < n; i++) {
                medMonths = arr[i].expiry.year * 12 + arr[i].expiry.month;
                if (medMonths < nowMonths) {
                    printf("EXPIRED: %s (%02d/%d)\n", arr[i].medicineName, arr[i].expiry.month, arr[i].expiry.year);
                    found = 1;
                } else if (medMonths <= nowMonths + 3) {
                    printf("Expiring soon: %s (%02d/%d)\n", arr[i].medicineName, arr[i].expiry.month, arr[i].expiry.year);
                    found = 1;
                }
            }
            if (!found) printf("Nothing expired or expiring soon.\n");
        }
        else if (choice == 8) {
            showAll(arr, n);
        }
    } while (choice != 0);

    showAll(arr, n);
    free(arr);
    return 0;
}
