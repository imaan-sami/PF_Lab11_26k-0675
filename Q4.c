#include <stdio.h>
#include <ctype.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

const char *typeName(char t) {
    if (t == 'L') return "Light";
    if (t == 'F') return "Fan";
    return "AC";
}

void toggleDevice(Device *d) {
    if (d->isOn == 1) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Level must be 0 to 5.\n");
        return;
    }
    if (d->isOn == 0) {
        printf("Device is OFF. Turn it ON first.\n");
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (d->isOn == 1)
        return d->powerRating * hours * (d->level / 5.0);
    return 0;
}

void updateHours(Device *d, float hours) {
    if (d->isOn == 1)
        d->hoursUsed += hours;
}

void printDeviceStatus(Device *d) {
    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n",
           d->deviceName, typeName(d->deviceType),
           d->isOn ? "ON" : "OFF", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n) {
    Device *p;
    for (p = devices; p < devices + n; p++) {
        p->isOn = 0;
        p->level = 0;
    }
}

int main() {
    Device devices[20];
    int n, i, choice, lvl;
    float hrs;
    Device *ptr;

    printf("How many devices (max 20)? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\n--- Device %d ---\n", i + 1);
        printf("Name: ");
        scanf(" %[^\n]", devices[i].deviceName);
        printf("Type (L=Light, F=Fan, C=AC): ");
        scanf(" %c", &devices[i].deviceType);
        devices[i].deviceType = toupper(devices[i].deviceType);
        printf("Power rating (watts): ");
        scanf("%f", &devices[i].powerRating);
        printf("Is it ON? (1=ON, 0=OFF): ");
        scanf("%d", &devices[i].isOn);
        printf("Level (0-5): ");
        scanf("%d", &devices[i].level);
        if (devices[i].isOn == 0) devices[i].level = 0;
        printf("Hours used today: ");
        scanf("%f", &devices[i].hoursUsed);
    }

    printf("\n=== All devices ===\n");
    for (i = 0; i < n; i++)
        printDeviceStatus(&devices[i]);

    printf("\nToggle which device (1-%d)? ", n);
    scanf("%d", &choice);
    if (choice >= 1 && choice <= n) {
        toggleDevice(&devices[choice - 1]);
        printDeviceStatus(&devices[choice - 1]);
    }

    printf("\nSet level of which device (1-%d)? ", n);
    scanf("%d", &choice);
    printf("New level: ");
    scanf("%d", &lvl);
    if (choice >= 1 && choice <= n) {
        setLevel(&devices[choice - 1], lvl);
        printDeviceStatus(&devices[choice - 1]);
    }

    printf("\nAdd hours to which device (1-%d)? ", n);
    scanf("%d", &choice);
    printf("Hours to add: ");
    scanf("%f", &hrs);
    if (choice >= 1 && choice <= n) {
        updateHours(&devices[choice - 1], hrs);
        printDeviceStatus(&devices[choice - 1]);
    }

    int countOn = 0;
    float totalWh = 0, usage, maxUsage = -1;
    Device *mostPower = devices;
    Device *mostHours = devices;

    for (i = 0; i < n; i++) {
        ptr = &devices[i];

        if (ptr->isOn == 1)
            countOn++;

        usage = calculatePowerUsage(ptr, ptr->hoursUsed);
        totalWh += usage;
        if (usage > maxUsage) {
            maxUsage = usage;
            mostPower = ptr;
        }

        if (ptr->hoursUsed > mostHours->hoursUsed)
            mostHours = ptr;
    }

    printf("\nDevices ON: %d\n", countOn);
    printf("Most power used: %s (%.1f Wh)\n", mostPower->deviceName, maxUsage);
    printf("Total power used: %.1f Wh\n", totalWh);
    printf("Most hours used: %s (%.1f hrs)\n", mostHours->deviceName, mostHours->hoursUsed);
    if (mostHours->hoursUsed > 8)
        printf("WARNING: %s was used for more than 8 hours!\n", mostHours->deviceName);

    printf("Total daily energy cost: Rs. %.2f\n", totalWh / 1000.0 * 15);

    masterOff(devices, n);
    printf("\nAfter master off:\n");
    for (i = 0; i < n; i++)
        printDeviceStatus(&devices[i]);

    return 0;
}
