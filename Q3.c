#include <stdio.h>
#include <ctype.h>

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

int sameName(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower(a[i]) != tolower(b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

void printRoster(Character *arr, int n) {
    int i;
    printf("\n%-15s %-6s %-6s %-5s %-5s %-5s %-10s\n", "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power");
    printf("--------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-15s %-6c %-6d %-5d %-5d %-5d %-10.2f\n",
               arr[i].name, arr[i].classType, arr[i].health,
               arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    printf("\n+------------------------+\n");
    printf("| Name   : %-13s |\n", c->name);
    printf("| Class  : %-13c |\n", c->classType);
    printf("| Health : %-13d |\n", c->health);
    printf("| Attack : %-13d |\n", c->attack);
    printf("| Defense: %-13d |\n", c->defense);
    printf("| Speed  : %-13d |\n", c->speed);
    printf("| Power  : %-13.2f |\n", c->powerScore);
    printf("+------------------------+\n");
}

int main() {
    Character list[20];
    int n, i, j, duplicate, best;
    int warriors = 0, mages = 0, archers = 0;

    printf("How many characters (max 20)? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\n--- Character %d ---\n", i + 1);

        do {
            duplicate = 0;
            printf("Name (one word): ");
            scanf("%s", list[i].name);
            for (j = 0; j < i; j++) {
                if (sameName(list[i].name, list[j].name)) {
                    duplicate = 1;
                    printf("This name is already used. Try again.\n");
                }
            }
        } while (duplicate == 1);

        printf("Class (W/M/A): ");
        scanf(" %c", &list[i].classType);
        list[i].classType = toupper(list[i].classType);
        printf("Health: ");
        scanf("%d", &list[i].health);
        printf("Attack: ");
        scanf("%d", &list[i].attack);
        printf("Defense: ");
        scanf("%d", &list[i].defense);
        printf("Speed: ");
        scanf("%d", &list[i].speed);
    }

    for (i = 0; i < n; i++) {
        while (list[i].health < 100 || list[i].health > 1000) {
            printf("%s: Health must be 100-1000. Enter again: ", list[i].name);
            scanf("%d", &list[i].health);
        }
        while (list[i].attack < 10 || list[i].attack > 100) {
            printf("%s: Attack must be 10-100. Enter again: ", list[i].name);
            scanf("%d", &list[i].attack);
        }
        while (list[i].defense < 10 || list[i].defense > 100) {
            printf("%s: Defense must be 10-100. Enter again: ", list[i].name);
            scanf("%d", &list[i].defense);
        }
        while (list[i].speed < 10 || list[i].speed > 100) {
            printf("%s: Speed must be 10-100. Enter again: ", list[i].name);
            scanf("%d", &list[i].speed);
        }
    }

    for (i = 0; i < n; i++) {
        list[i].powerScore = list[i].health * 0.3 + list[i].attack * 0.3
                           + list[i].defense * 0.2 + list[i].speed * 0.2;
    }

    best = 0;
    i = 1;
    while (i < n) {
        if (list[i].powerScore > list[best].powerScore)
            best = i;
        i++;
    }
    printf("\nHighest power: %s (%.2f)\n", list[best].name, list[best].powerScore);

    for (i = 0; i < n; i++) {
        if (list[i].classType == 'W') warriors++;
        else if (list[i].classType == 'M') mages++;
        else archers++;
    }
    printf("Warriors: %d, Mages: %d, Archers: %d\n", warriors, mages, archers);

    for (i = 0; i < n; i++) {
        if (list[i].powerScore > 700 && list[i].attack > 80)
            printf("WARNING: %s is overpowered!\n", list[i].name);
    }

    printRoster(list, n);
    printCharacterCard(&list[best]);

    return 0;
}
