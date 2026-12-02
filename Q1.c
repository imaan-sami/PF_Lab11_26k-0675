#include <stdio.h>
 
typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;
 
void printCard(LoyaltyCard c) {
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}
 
void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought = c->cupsBought + cups;
    c->totalSpent = c->totalSpent + cups * pricePerCup;
}
 
int main() {
    LoyaltyCard c1, c2;
    float avg1 = 0, avg2 = 0;
    const char *tier1, *tier2;
    int cups, waiting, bonus;
    float price;
 
    printf("--- Card 1 ---\n");
    printf("Name: ");
    scanf(" %[^\n]", c1.customerName);
    printf("Card number: ");
    scanf("%d", &c1.cardNumber);
    printf("Cups bought: ");
    scanf("%d", &c1.cupsBought);
    printf("Total spent (Rs.): ");
    scanf("%f", &c1.totalSpent);
 
    printf("\n--- Card 2 ---\n");
    printf("Name: ");
    scanf(" %[^\n]", c2.customerName);
    printf("Card number: ");
    scanf("%d", &c2.cardNumber);
    printf("Cups bought: ");
    scanf("%d", &c2.cupsBought);
    printf("Total spent (Rs.): ");
    scanf("%f", &c2.totalSpent);
 
    printf("\n");
    if (c1.cupsBought > c2.cupsBought)
        printf("%s has bought more cups.\n", c1.customerName);
    else if (c2.cupsBought > c1.cupsBought)
        printf("%s has bought more cups.\n", c2.customerName);
    else
        printf("Both bought the same number of cups.\n");
 
    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);
 
    if (c1.cupsBought > 0) avg1 = c1.totalSpent / c1.cupsBought;
    if (c2.cupsBought > 0) avg2 = c2.totalSpent / c2.cupsBought;
    printf("\nAverage per cup of %s: Rs. %.2f\n", c1.customerName, avg1);
    printf("Average per cup of %s: Rs. %.2f\n", c2.customerName, avg2);
 

    switch (c1.cupsBought / 5) {
        case 0: case 1:
            tier1 = "Bronze"; break;
        case 2: case 3: case 4:
            tier1 = "Silver"; break;
        case 5: case 6: case 7: case 8: case 9:
            tier1 = "Gold"; break;
        default:
            tier1 = "Platinum";
    }
    switch (c2.cupsBought / 5) {
        case 0: case 1:
            tier2 = "Bronze"; break;
        case 2: case 3: case 4:
            tier2 = "Silver"; break;
        case 5: case 6: case 7: case 8: case 9:
            tier2 = "Gold"; break;
        default:
            tier2 = "Platinum";
    }
    printf("\n%s is %s\n", c1.customerName, tier1);
    printf("%s is %s\n", c2.customerName, tier2);
 
    printf("\nCups to add to card 1: ");
    scanf("%d", &cups);
    printf("Price per cup: ");
    scanf("%f", &price);
    addCups(&c1, cups, price);
 
    printf("Cups to add to card 2: ");
    scanf("%d", &cups);
    printf("Price per cup: ");
    scanf("%f", &price);
    addCups(&c2, cups, price);

    waiting = c1.cupsBought;
    while (waiting >= 10) {
        bonus = waiting / 10;                
        c1.cupsBought = c1.cupsBought + bonus;
        waiting = waiting % 10 + bonus;       
    }
 
    waiting = c2.cupsBought;
    while (waiting >= 10) {
        bonus = waiting / 10;
        c2.cupsBought = c2.cupsBought + bonus;
        waiting = waiting % 10 + bonus;
    }
 

    printf("\n--- After bonus ---\n");
    printCard(c1);
    printf("\n");
    printCard(c2);
 
    return 0;
}
 

