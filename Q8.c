#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

int fleet[3] = {3, 2, 1};

int typeIndex(char c) {
    if (c == 'E') return 0;
    if (c == 'S') return 1;
    return 2;
}

const char *typeName(char c) {
    if (c == 'E') return "Economy";
    if (c == 'S') return "Sedan";
    return "Luxury";
}

float getRate(char car, char unit) {
    if (car == 'E') return (unit == 'H') ? 500 : 8000;
    if (car == 'S') return (unit == 'H') ? 700 : 11000;
    return (unit == 'H') ? 1200 : 18000;
}

int toHours(Rental *r) {
    if (r->unit == 'D') return r->duration * 24;
    return r->duration;
}

float getDiscount(Rental *r) {
    float days = toHours(r) / 24.0;
    if (days > 7) return 0.10;
    if (days > 3) return 0.05;
    return 0;
}

int main() {
    Rental *arr = (Rental *)malloc(1 * sizeof(Rental));
    int n = 0, choice, i, rented;
    char car, unit;
    Rental *p;

    if (arr == NULL) return 1;

    do {
        printf("\n1. Rent a car\n2. Daily report & invoices\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Car type (E=Economy, S=Sedan, L=Luxury): ");
            scanf(" %c", &car);
            car = toupper(car);
            if (car != 'E' && car != 'S' && car != 'L') {
                printf("Wrong car type.\n");
                continue;
            }

            rented = 0;
            for (i = 0; i < n; i++)
                if (arr[i].carType == car)
                    rented++;
            if (rented >= fleet[typeIndex(car)]) {
                printf("Sorry, no %s car is available.\n", typeName(car));
                continue;
            }

            printf("Rent for hours or days? (H/D): ");
            scanf(" %c", &unit);
            unit = toupper(unit);
            if (unit != 'H' && unit != 'D') {
                printf("Wrong unit.\n");
                continue;
            }

            Rental *tmp = (Rental *)realloc(arr, (n + 1) * sizeof(Rental));
            if (tmp == NULL) {
                printf("No memory!\n");
                continue;
            }
            arr = tmp;

            arr[n].carType = car;
            arr[n].unit = unit;
            printf("Customer name: ");
            scanf(" %49[^\n]", arr[n].customerName);
            printf("Duration: ");
            scanf("%d", &arr[n].duration);

            float base = getRate(car, unit) * arr[n].duration;
            float afterDiscount = base - base * getDiscount(&arr[n]);
            arr[n].totalCost = afterDiscount * 1.16;
            printf("Total payable: Rs. %.2f\n", arr[n].totalCost);
            n++;
        }
        else if (choice == 2) {
            if (n == 0) {
                printf("No rentals yet.\n");
                continue;
            }

            int totalHours = 0, maxHours = 0;
            float revenue = 0, typeRevenue[3] = {0, 0, 0};
            char *topCustomer = arr[0].customerName;

            for (p = arr; p < arr + n; p++) {
                totalHours += toHours(p);
                revenue += p->totalCost;
                typeRevenue[typeIndex(p->carType)] += p->totalCost;
                if (toHours(p) > maxHours) {
                    maxHours = toHours(p);
                    topCustomer = p->customerName;
                }
            }

            printf("\n===== DAILY SUMMARY =====\n");
            printf("Total rental time : %d hours\n", totalHours);
            printf("Average duration  : %.1f hours\n", (float)totalHours / n);
            printf("Longest rental    : %d hours (%s)\n", maxHours, topCustomer);
            printf("Total revenue     : Rs. %.2f\n", revenue);
            printf("Economy revenue   : Rs. %.2f\n", typeRevenue[0]);
            printf("Sedan revenue     : Rs. %.2f\n", typeRevenue[1]);
            printf("Luxury revenue    : Rs. %.2f\n", typeRevenue[2]);

            for (p = arr; p < arr + n; p++) {
                float rate = getRate(p->carType, p->unit);
                float base = rate * p->duration;
                float disc = base * getDiscount(p);
                float tax = (base - disc) * 0.16;
                printf("\n----- INVOICE -----\n");
                printf("Customer : %s\n", p->customerName);
                printf("Car      : %s\n", typeName(p->carType));
                printf("Duration : %d %s\n", p->duration, p->unit == 'H' ? "hour(s)" : "day(s)");
                printf("Rate     : Rs. %.0f per %s\n", rate, p->unit == 'H' ? "hour" : "day");
                printf("Amount   : Rs. %.2f\n", base);
                printf("Discount : %.0f%% (Rs. %.2f)\n", getDiscount(p) * 100, disc);
                printf("Tax 16%%  : Rs. %.2f\n", tax);
                printf("TOTAL    : Rs. %.2f\n", p->totalCost);
            }
        }
    } while (choice != 0);

    free(arr);
    return 0;
}
