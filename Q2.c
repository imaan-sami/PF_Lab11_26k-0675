
#include <stdio.h>
#include <ctype.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp {
    int hour;
    int minute;
    int second;
};

struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};


void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp;
    temp = *a;
    *a = *b;
    *b = temp;
}


void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-15s | %-20s | %-20s\n", "", "Order A", "Order B");
    printf("------------------------------------------------------------\n");
    printf("%-15s | %-20d | %-20d\n", "Order ID", a->orderID, b->orderID);
    printf("%-15s | %-20s | %-20s\n", "Customer", a->customerName, b->customerName);
    printf("%-15s | %-20s | %-20s\n", "Street", a->address.street, b->address.street);
    printf("%-15s | %-20s | %-20s\n", "City", a->address.city, b->address.city);
    printf("%-15s | %-20s | %-20s\n", "Postal code", a->address.postalCode, b->address.postalCode);
    printf("%-15s | %02d:%02d:%02d             | %02d:%02d:%02d\n", "Order time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-15s | %02d:%02d:%02d             | %02d:%02d:%02d\n", "Delivery time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-15s | %-20c | %-20c\n", "Size", a->pizzaSize, b->pizzaSize);
    printf("%-15s | %-20.2f | %-20.2f\n", "Price", a->price, b->price);
}

int main() {
    struct PizzaOrder orders[2];
    int i, k, result, valid, minutesToAdd;
    char a, b;
    int secs[2];


    for (i = 0; i < 2; i++) {
        printf("\n--- Order %d ---\n", i + 1);
        printf("Order ID: ");
        scanf("%d", &orders[i].orderID);
        printf("Customer name: ");
        scanf(" %[^\n]", orders[i].customerName);
        printf("Street: ");
        scanf(" %[^\n]", orders[i].address.street);
        printf("City: ");
        scanf(" %[^\n]", orders[i].address.city);
        printf("Postal code: ");
        scanf("%s", orders[i].address.postalCode);
        printf("Order time (hour minute second): ");
        scanf("%d %d %d", &orders[i].orderTime.hour, &orders[i].orderTime.minute, &orders[i].orderTime.second);
        printf("Pizza size (S/M/L): ");
        scanf(" %c", &orders[i].pizzaSize);
        printf("Price: ");
        scanf("%f", &orders[i].price);
    }


    result = 0;  
    for (i = 0; ; i++) {
        a = tolower(orders[0].address.city[i]);
        b = tolower(orders[1].address.city[i]);
        if (a != b) {
            if (a < b) result = -1;
            else result = 1;
            break;
        }
        if (a == '\0') break;  
    }
    if (result == -1)
        printf("\n'%s' comes first alphabetically.\n", orders[0].address.city);
    else if (result == 1)
        printf("\n'%s' comes first alphabetically.\n", orders[1].address.city);
    else
        printf("\nBoth cities are the same.\n");

   
    for (k = 0; k < 2; k++) {
        valid = 1;
        i = 0;
        while (orders[k].address.postalCode[i] != '\0') {
            if (!isdigit(orders[k].address.postalCode[i]))
                valid = 0;
            i++;
        }
        if (valid == 0)
            printf("Postal code of order %d: Invalid\n", k + 1);
        else
            printf("Postal code of order %d: OK\n", k + 1);
    }

   
    for (k = 0; k < 2; k++)
        secs[k] = orders[k].orderTime.hour * 3600 + orders[k].orderTime.minute * 60 + orders[k].orderTime.second;

    if (secs[0] < secs[1])
        printf("Order 1 was placed earlier.\n");
    else if (secs[1] < secs[0])
        printf("Order 2 was placed earlier.\n");
    else
        printf("Both orders were placed at the same time.\n");


    printf("\nBefore swap: %s, %s\n", orders[0].customerName, orders[1].customerName);
    swapOrders(&orders[0], &orders[1]);
    printf("After swap : %s, %s\n", orders[0].customerName, orders[1].customerName);

    do {
        printf("\nMinutes to add (1-120): ");
        scanf("%d", &minutesToAdd);
    } while (minutesToAdd < 1 || minutesToAdd > 120);

    for (k = 0; k < 2; k++) {
        orders[k].deliveryTime = orders[k].orderTime;       
        orders[k].deliveryTime.minute += minutesToAdd;

        while (orders[k].deliveryTime.minute >= 60) {       
            orders[k].deliveryTime.minute -= 60;
            orders[k].deliveryTime.hour += 1;
        }
        if (orders[k].deliveryTime.hour >= 24) {          
            orders[k].deliveryTime.hour -= 24;
            printf("Next day delivery (order of %s)\n", orders[k].customerName);
        }
    }


    printComparison(&orders[0], &orders[1]);


    int best = 0;
    for (i = 1; i < 2; i++) {
        if (orders[i].price > orders[best].price)
            best = i;
    }
    if (orders[0].price == orders[1].price)
        printf("\nBoth orders have the same price.\n");
    else {
        float diff = orders[best].price - orders[1 - best].price;
        printf("\n%s has the higher price. Difference = %.2f\n", orders[best].customerName, diff);
    }

    return 0;
}
