#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

void showSummary(Reading *arr, int n, float high, float low) {
    int i, hi = 0, lo = 0, highCount = 0, lowCount = 0;
    int run = 0, bestRun = 0, bestEnd = 0;
    float sum = 0, diff;

    if (n == 0) {
        printf("No readings yet.\n");
        return;
    }

    printf("\n%-4s %-8s %-8s\n", "No", "Time", "Temp");
    for (i = 0; i < n; i++)
        printf("%-4d %02d:%02d    %.1f\n", i + 1, arr[i].hour, arr[i].minute, arr[i].temperature);

    for (i = 0; i < n; i++) {
        sum += arr[i].temperature;
        if (arr[i].temperature > arr[hi].temperature) hi = i;
        if (arr[i].temperature < arr[lo].temperature) lo = i;
        if (arr[i].temperature > high) highCount++;
        if (arr[i].temperature < low) lowCount++;

        if (arr[i].temperature > high) {
            run++;
            if (run > bestRun) {
                bestRun = run;
                bestEnd = i;
            }
        } else {
            run = 0;
        }
    }

    printf("\nHighest: %.1f at %02d:%02d\n", arr[hi].temperature, arr[hi].hour, arr[hi].minute);
    printf("Lowest : %.1f at %02d:%02d\n", arr[lo].temperature, arr[lo].hour, arr[lo].minute);
    printf("Readings above high threshold (%.1f): %d\n", high, highCount);
    printf("Readings below low threshold (%.1f): %d\n", low, lowCount);
    printf("Average: %.2f\n", sum / n);
    printf("Range  : %.2f\n", arr[hi].temperature - arr[lo].temperature);

    printf("\nSudden changes:\n");
    int found = 0;
    for (i = 1; i < n; i++) {
        diff = arr[i].temperature - arr[i - 1].temperature;
        if (diff < 0) diff = -diff;
        if (diff > 5) {
            printf("  Between %02d:%02d and %02d:%02d (change of %.1f)\n",
                   arr[i - 1].hour, arr[i - 1].minute, arr[i].hour, arr[i].minute, diff);
            found = 1;
        }
    }
    if (!found) printf("  None\n");

    if (bestRun > 0)
        printf("\nLongest alert period: %d readings (from %02d:%02d to %02d:%02d)\n", bestRun,
               arr[bestEnd - bestRun + 1].hour, arr[bestEnd - bestRun + 1].minute,
               arr[bestEnd].hour, arr[bestEnd].minute);
    else
        printf("\nNo high alert period.\n");
}

int main() {
    Reading *arr = (Reading *)malloc(1 * sizeof(Reading));
    int n = 0, choice, h, m, valid, pos, i;
    float t, high, low;

    if (arr == NULL) return 1;

    printf("High alert threshold: ");
    scanf("%f", &high);
    printf("Low alert threshold: ");
    scanf("%f", &low);

    do {
        printf("\n1. Add reading\n2. Delete reading\n3. Show summary\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            do {
                valid = 1;
                printf("Hour (0-23): ");
                scanf("%d", &h);
                printf("Minute (0-59): ");
                scanf("%d", &m);
                if (h < 0 || h > 23 || m < 0 || m > 59) {
                    printf("Invalid time. Try again.\n");
                    valid = 0;
                } else if (n > 0 && h * 60 + m < arr[n - 1].hour * 60 + arr[n - 1].minute) {
                    printf("Time is earlier than the previous reading. Try again.\n");
                    valid = 0;
                }
            } while (valid == 0);

            printf("Temperature: ");
            scanf("%f", &t);

            Reading *temp = (Reading *)realloc(arr, (n + 1) * sizeof(Reading));
            if (temp == NULL) {
                printf("No memory!\n");
            } else {
                arr = temp;
                arr[n].hour = h;
                arr[n].minute = m;
                arr[n].temperature = t;
                n++;
            }
        }
        else if (choice == 2) {
            printf("Reading number to delete (1-%d): ", n);
            scanf("%d", &pos);
            if (pos < 1 || pos > n) {
                printf("Invalid number.\n");
            } else {
                for (i = pos - 1; i < n - 1; i++)
                    arr[i] = arr[i + 1];
                n--;
                if (n > 0) {
                    Reading *temp = (Reading *)realloc(arr, n * sizeof(Reading));
                    if (temp != NULL) arr = temp;
                }
                printf("Deleted.\n");
            }
        }
        else if (choice == 3) {
            showSummary(arr, n, high, low);
        }
    } while (choice != 0);

    free(arr);
    return 0;
}
