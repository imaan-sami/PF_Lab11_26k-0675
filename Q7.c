#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y) {
    if (m == 2) {
        if (isLeap(y)) return 29;
        return 28;
    }
    if (m == 4 || m == 6 || m == 9 || m == 11)
        return 30;
    return 31;
}

void nextDay(Date *d) {
    d->day++;
    if (d->day > daysInMonth(d->month, d->year)) {
        d->day = 1;
        d->month++;
        if (d->month > 12) {
            d->month = 1;
            d->year++;
        }
    }
}

void calculateDueDate(Checkout *c) {
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++)
        nextDay(&c->dueDate);
}

int isBefore(Date a, Date b) {
    if (a.year != b.year) return a.year < b.year;
    if (a.month != b.month) return a.month < b.month;
    return a.day < b.day;
}

void readDate(Date *d) {
    int ok;
    do {
        printf("Date (day month year): ");
        scanf("%d %d %d", &d->day, &d->month, &d->year);
        ok = 1;
        if (d->month < 1 || d->month > 12 || d->day < 1 || d->day > daysInMonth(d->month, d->year)) {
            printf("Invalid date. Try again.\n");
            ok = 0;
        }
    } while (ok == 0);
}

int booksOfMember(Checkout *arr, int n, const char *id) {
    int i, count = 0;
    for (i = 0; i < n; i++)
        if (strcmp(arr[i].memberID, id) == 0)
            count++;
    return count;
}

void showAll(Checkout *arr, int n) {
    int i;
    if (n == 0) {
        printf("No records.\n");
        return;
    }
    printf("\n%-25s %-10s %-12s %-5s %-12s\n", "Book", "Member", "Checkout", "Days", "Due date");
    for (i = 0; i < n; i++) {
        printf("%-25s %-10s %02d/%02d/%-6d %-5d %02d/%02d/%d\n",
               arr[i].bookTitle, arr[i].memberID,
               arr[i].checkoutTime.day, arr[i].checkoutTime.month, arr[i].checkoutTime.year,
               arr[i].returnDueDays,
               arr[i].dueDate.day, arr[i].dueDate.month, arr[i].dueDate.year);
    }
}

int main() {
    Checkout *arr = (Checkout *)malloc(1 * sizeof(Checkout));
    int n = 0, choice, i, j, late, found;
    char id[10], title[60];
    Date today, temp;

    if (arr == NULL) return 1;

    do {
        printf("\n1. Check out a book\n2. Return a book\n3. Overdue books & fines\n"
               "4. Books per member\n5. Show all records\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Member ID: ");
            scanf("%9s", id);
            if (booksOfMember(arr, n, id) >= 3) {
                printf("Error: this member already has 3 books.\n");
            } else {
                Checkout *tmp = (Checkout *)realloc(arr, (n + 1) * sizeof(Checkout));
                if (tmp == NULL) {
                    printf("No memory!\n");
                } else {
                    arr = tmp;
                    strcpy(arr[n].memberID, id);
                    printf("Book title: ");
                    scanf(" %59[^\n]", arr[n].bookTitle);
                    printf("Checkout ");
                    readDate(&arr[n].checkoutTime);
                    printf("Return period (days): ");
                    scanf("%d", &arr[n].returnDueDays);
                    calculateDueDate(&arr[n]);
                    printf("Due date: %02d/%02d/%d\n", arr[n].dueDate.day, arr[n].dueDate.month, arr[n].dueDate.year);
                    n++;
                }
            }
        }
        else if (choice == 2) {
            printf("Member ID: ");
            scanf("%9s", id);
            printf("Book title: ");
            scanf(" %59[^\n]", title);
            found = -1;
            for (i = 0; i < n; i++)
                if (strcmp(arr[i].memberID, id) == 0 && strcmp(arr[i].bookTitle, title) == 0)
                    found = i;
            if (found == -1) {
                printf("Record not found.\n");
            } else {
                for (i = found; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                if (n > 0) {
                    Checkout *tmp = (Checkout *)realloc(arr, n * sizeof(Checkout));
                    if (tmp != NULL) arr = tmp;
                }
                printf("Book returned.\n");
            }
        }
        else if (choice == 3) {
            printf("Today's ");
            readDate(&today);
            found = 0;
            for (i = 0; i < n; i++) {
                if (isBefore(arr[i].dueDate, today)) {
                    late = 0;
                    temp = arr[i].dueDate;
                    while (isBefore(temp, today)) {
                        nextDay(&temp);
                        late++;
                    }
                    printf("%s (member %s): %d days late, fine Rs. %d\n",
                           arr[i].bookTitle, arr[i].memberID, late, late * 20);
                    found = 1;
                }
            }
            if (!found) printf("No overdue books.\n");
        }
        else if (choice == 4) {
            for (i = 0; i < n; i++) {
                int seenBefore = 0;
                for (j = 0; j < i; j++)
                    if (strcmp(arr[j].memberID, arr[i].memberID) == 0)
                        seenBefore = 1;
                if (!seenBefore)
                    printf("Member %s: %d book(s)\n", arr[i].memberID, booksOfMember(arr, n, arr[i].memberID));
            }
            if (n == 0) printf("No books checked out.\n");
        }
        else if (choice == 5) {
            showAll(arr, n);
        }
    } while (choice != 0);

    free(arr);
    return 0;
}
