#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll) {
    int i, len = strlen(roll);
    if (len < 6 || len > 12)
        return 0;
    for (i = 0; i < len; i++) {
        if (!isalnum((unsigned char)roll[i]))
            return 0;
    }
    return 1;
}

int compareIgnoreCase(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return tolower((unsigned char)*a) - tolower((unsigned char)*b);
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int findRoll(Seat *arr, int n, const char *roll) {
    int i;
    for (i = 0; i < n; i++) {
        if (compareIgnoreCase(arr[i].rollNumber, roll) == 0)
            return i;
    }
    return -1;
}

void assignSeats(Seat *arr, int n, int capacity) {
    int i, j;
    Seat temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (compareIgnoreCase(arr[j].rollNumber, arr[j + 1].rollNumber) > 0) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    for (i = 0; i < n; i++) {
        arr[i].hallNumber = i / capacity + 1;
        snprintf(arr[i].seatNumber, 12, "H%d-S%02d", arr[i].hallNumber, i % capacity + 1);
    }
}

void displayPlan(Seat *arr, int n) {
    int i, hall, lastHall = 0;
    if (n == 0) {
        printf("No students yet.\n");
        return;
    }
    hall = arr[n - 1].hallNumber;
    for (lastHall = 1; lastHall <= hall; lastHall++) {
        printf("\n=== Hall %d ===\n", lastHall);
        for (i = 0; i < n; i++) {
            if (arr[i].hallNumber == lastHall)
                printf("%-8s %-14s %s\n", arr[i].seatNumber, arr[i].rollNumber, arr[i].studentName);
        }
    }
}

int main() {
    Seat *arr = (Seat *)malloc(1 * sizeof(Seat));
    int n = 0, capacity, choice, idx, i;
    char roll[50], name[100];

    if (arr == NULL) {
        printf("No memory!\n");
        return 1;
    }

    printf("Seats in each hall: ");
    scanf("%d", &capacity);
    if (capacity < 1) capacity = 1;

    do {
        printf("\n1. Add student\n2. Remove student\n3. Search student\n4. Show seating plan\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Roll number: ");
            scanf("%49s", roll);
            if (!isValidRoll(roll)) {
                printf("Invalid roll number (6-12 letters/digits only).\n");
            } else if (findRoll(arr, n, roll) != -1) {
                printf("This roll number already exists.\n");
            } else {
                printf("Name: ");
                scanf(" %99[^\n]", name);

                Seat *temp = (Seat *)realloc(arr, (n + 1) * sizeof(Seat));
                if (temp == NULL) {
                    printf("No memory!\n");
                } else {
                    arr = temp;
                    arr[n].studentName = (char *)malloc(strlen(name) + 1);
                    strcpy(arr[n].studentName, name);
                    strcpy(arr[n].rollNumber, roll);
                    n++;
                    assignSeats(arr, n, capacity);
                    printf("Student added.\n");
                }
            }
        }
        else if (choice == 2) {
            printf("Roll number to remove: ");
            scanf("%49s", roll);
            idx = findRoll(arr, n, roll);
            if (idx == -1) {
                printf("Not found.\n");
            } else {
                free(arr[idx].studentName);
                for (i = idx; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                if (n > 0) {
                    Seat *temp = (Seat *)realloc(arr, n * sizeof(Seat));
                    if (temp != NULL) arr = temp;
                }
                assignSeats(arr, n, capacity);
                printf("Student removed.\n");
            }
        }
        else if (choice == 3) {
            printf("Roll number to search: ");
            scanf("%49s", roll);
            idx = findRoll(arr, n, roll);
            if (idx == -1)
                printf("Not found.\n");
            else
                printf("%s -> Seat %s (Hall %d)\n", arr[idx].studentName, arr[idx].seatNumber, arr[idx].hallNumber);
        }
        else if (choice == 4) {
            displayPlan(arr, n);
        }
    } while (choice != 0);

    for (i = 0; i < n; i++)
        free(arr[i].studentName);
    free(arr);

    return 0;
}
