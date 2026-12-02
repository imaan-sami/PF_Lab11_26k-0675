#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int totalEntries(Gate *g, int n) {
    int i, sum = 0;
    for (i = 0; i < n; i++) sum += g[i].entries;
    return sum;
}

int totalExits(Gate *g, int n) {
    int i, sum = 0;
    for (i = 0; i < n; i++) sum += g[i].exits;
    return sum;
}

int findGate(Gate *g, int n, int id) {
    int i;
    for (i = 0; i < n; i++)
        if (g[i].gateID == id)
            return i;
    return -1;
}

void showReport(Gate *g, int n, int capacity) {
    int i, j, total = totalEntries(g, n), inside = total - totalExits(g, n), best = 0;
    Gate *copy, temp;

    printf("\n===== REPORT =====\n");
    printf("Total attendees (entries): %d\n", total);
    printf("People inside now        : %d (capacity %d)\n", inside, capacity);

    for (i = 1; i < n; i++)
        if (g[i].entries > g[best].entries)
            best = i;
    printf("Highest attendance gate  : Gate %d (%d entries)\n", g[best].gateID, g[best].entries);

    copy = (Gate *)malloc(n * sizeof(Gate));
    for (i = 0; i < n; i++) copy[i] = g[i];
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (copy[j].entries < copy[j + 1].entries) {
                temp = copy[j];
                copy[j] = copy[j + 1];
                copy[j + 1] = temp;
            }
        }
    }

    printf("\n%-6s %-8s %-8s %-8s %-8s\n", "Gate", "Entries", "Exits", "Share", "Status");
    for (i = 0; i < n; i++) {
        float share = 0;
        if (total > 0) share = copy[i].entries * 100.0 / total;
        printf("%-6d %-8d %-8d %-7.1f%% %-8s\n", copy[i].gateID, copy[i].entries, copy[i].exits,
               share, copy[i].isOpen ? "Open" : "Closed");
    }
    free(copy);
}

int main() {
    int n, capacity, i, choice, id, idx, people, inside;
    Gate *gates;

    printf("Venue maximum capacity: ");
    scanf("%d", &capacity);
    printf("How many gates to start with? ");
    scanf("%d", &n);
    if (n < 1) n = 1;

    gates = (Gate *)malloc(n * sizeof(Gate));
    if (gates == NULL) return 1;
    for (i = 0; i < n; i++) {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    do {
        inside = totalEntries(gates, n) - totalExits(gates, n);
        printf("\n[Inside: %d / %d]\n", inside, capacity);
        printf("1. Add gate\n2. Record entries\n3. Record exits\n4. Close gate\n5. Report\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Gate *tmp = (Gate *)realloc(gates, (n + 1) * sizeof(Gate));
            if (tmp == NULL) {
                printf("No memory!\n");
            } else {
                gates = tmp;
                gates[n].gateID = n + 1;
                gates[n].entries = 0;
                gates[n].exits = 0;
                gates[n].isOpen = 1;
                printf("Gate %d added.\n", n + 1);
                n++;
            }
        }
        else if (choice == 2 || choice == 3 || choice == 4) {
            printf("Gate number: ");
            scanf("%d", &id);
            idx = findGate(gates, n, id);
            if (idx == -1) {
                printf("No such gate.\n");
                continue;
            }

            if (choice == 4) {
                gates[idx].isOpen = 0;
                printf("Gate %d closed.\n", id);
            }
            else if (choice == 2) {
                if (gates[idx].isOpen == 0) {
                    printf("This gate is closed.\n");
                    continue;
                }
                printf("How many people entering? ");
                scanf("%d", &people);
                if (people < 0) {
                    printf("Invalid number.\n");
                } else if (inside + people > capacity) {
                    printf("Rejected: venue would go over its capacity.\n");
                } else {
                    gates[idx].entries += people;
                    inside += people;
                    if (inside * 100 >= capacity * 90)
                        printf("WARNING: venue is 90%% full or more!\n");
                }
            }
            else {
                printf("How many people leaving? ");
                scanf("%d", &people);
                if (people < 0) {
                    printf("Invalid number.\n");
                } else if (people > inside) {
                    printf("Rejected: only %d people are inside.\n", inside);
                } else {
                    gates[idx].exits += people;
                }
            }
        }
        else if (choice == 5) {
            showReport(gates, n, capacity);
        }
    } while (choice != 0);

    free(gates);
    return 0;
}
