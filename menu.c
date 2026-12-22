#include <stdio.h>
#include <string.h>
#include <time.h>
#include "menu.h"

void trimNewline(char str[]) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int getNextBillNumber(void) {
    FILE *fp;
    int lastBill = 0;

    fp = fopen("bill_no.txt", "r");
    if (fp != NULL) {
        if (fscanf(fp, "%d", &lastBill) != 1) {
            lastBill = 0;
        }
        fclose(fp);
    }

    lastBill++;

    fp = fopen("bill_no.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "%d", lastBill);
        fclose(fp);
    }

    return lastBill;
}

void getCurrentDateTime(char buffer[], int size) {
    time_t now;
    struct tm *t;

    now = time(NULL);
    t = localtime(&now);
    strftime(buffer, size, "%d-%m-%Y %I:%M %p", t);
}

void displayCategory(int category, const char *items[], int prices[], int count) {
    int i;

    if (category == 1) {
        printf("\n--- SOUTH INDIAN MENU ---\n");
    } else if (category == 2) {
        printf("\n--- NORTH INDIAN MENU ---\n");
    } else {
        printf("\n--- NEPALI MENU ---\n");
    }

    for (i = 0; i < count; i++) {
        printf("%d. %-22s Rs.%d\n", i + 1, items[i], prices[i]);
    }
}

int placeOrder(struct OrderItem orders[], int *orderCount, int *totalItems, int *subTotalAll) {
    const char *southItems[] = {"Masala Dosa", "Idli Sambar", "Medu Vada", "Plain Dosa", "Uttapam"};
    int southPrices[]        = {60, 40, 35, 45, 70};

    const char *northItems[] = {"Paneer Butter Masala", "Butter Naan", "Veg Biryani", "Chole Bhature", "Dal Makhani"};
    int northPrices[]        = {150, 40, 120, 100, 130};

    const char *nepaliItems[] = {"Momo", "Dal Bhat Tarkari", "Chicken Chowmein", "Sel Roti", "Thukpa"};
    int nepaliPrices[]        = {80, 120, 100, 40, 90};

    int category, itemChoice, quantity, subtotal;
    const char **selectedItems;
    int *selectedPrices;

    if (*orderCount >= MAX_ORDERS) {
        printf("Order limit reached!\n");
        return 0;
    }

    printf("\n1. South Indian Food\n2. North Indian Food\n3. Nepali Food\n");
    printf("Select category (1-3): ");
    if (scanf("%d", &category) != 1 || category < 1 || category > 3) {
        printf("Invalid category!\n");
        while (getchar() != '\n');
        return 0;
    }

    if (category == 1) {
        selectedItems = southItems;
        selectedPrices = southPrices;
    } else if (category == 2) {
        selectedItems = northItems;
        selectedPrices = northPrices;
    } else {
        selectedItems = nepaliItems;
        selectedPrices = nepaliPrices;
    }

    displayCategory(category, selectedItems, selectedPrices, 5);

    printf("Select item number (1-5): ");
    if (scanf("%d", &itemChoice) != 1 || itemChoice < 1 || itemChoice > 5) {
        printf("Invalid food choice!\n");
        while (getchar() != '\n');
        return 0;
    }

    printf("Enter quantity: ");
    if (scanf("%d", &quantity) != 1 || quantity <= 0) {
        printf("Invalid quantity!\n");
        while (getchar() != '\n');
        return 0;
    }

    subtotal = selectedPrices[itemChoice - 1] * quantity;

    orders[*orderCount].name     = selectedItems[itemChoice - 1];
    orders[*orderCount].price    = selectedPrices[itemChoice - 1];
    orders[*orderCount].quantity = quantity;
    orders[*orderCount].subtotal = subtotal;

    (*orderCount)++;
    *totalItems += quantity;
    *subTotalAll += subtotal;

    printf("Added: %s x %d = Rs.%d\n", selectedItems[itemChoice - 1], quantity, subtotal);
    return 1;
}

void saveReceiptToFile(int billNo, const char dateTime[], const char customerName[],
                       const char customerPhone[], struct OrderItem orders[],
                       int orderCount, int totalItems, int subTotalAll,
                       float discount, float gst, float finalTotal) {
    FILE *fp;
    int i;

    fp = fopen("bills.txt", "a");
    if (fp == NULL) {
        printf("\nError: Could not open bills.txt to save receipt.\n");
        return;
    }

    fprintf(fp, "================= CUSTOMER RECEIPT =================\n");
    fprintf(fp, "Bill No.      : %04d\n", billNo(;
    fprintf(fp, "Date & Time   : %s\n", dateTime);
    fprintf(fp, "Customer Name : %s\n", customerName);
    fprintf(fp, "Phone Number  : %s\n", customerPhone);
    fprintf(fp, "----------------------------------------------------\n");
    fprintf(fp, "%-22s %5s %5s %10s\n", "Item", "Price", "Qty", "Subtotal");
    fprintf(fp, "----------------------------------------------------\n");

    for (i = 0; i < orderCount; i++) {
        fprintf(fp, "%-22s %5d %5d %10d\n",
                orders[i].name,
                orders[i].price,
                orders[i].quantity,
                orders[i].subtotal);
    }

    fprintf(fp, "----------------------------------------------------\n");
    fprintf(fp, "Total Items          : %d\n", totalItems);
    fprintf(fp, "Subtotal             : Rs. %.2f\n", (float)subTotalAll);
    fprintf(fp, "Discount (10%% >=500) : -Rs. %.2f\n", discount);
    fprintf(fp, "GST (5%%)             : +Rs. %.2f\n", gst);
    fprintf(fp, "GRAND TOTAL          : Rs. %.2f\n", finalTotal);
    fprintf(fp, "====================================================\n\n");

    fclose(fp);
    printf("\nReceipt #%04d saved to bills.txt!\n", billNo);
}

void printReceipt(const char customerName[], const char customerPhone[],
                  struct OrderItem orders[], int orderCount, int totalItems, int subTotalAll) {
    int i;
    int billNo;
    char dateTime[40];
    float discount = 0.0f;
    float afterDiscount;
    float gst;
    float finalTotal;

    if (orderCount == 0) {
        printf("\nNo items ordered.\n");
        return;
    }

    billNo = getNextBillNumber();
    getCurrentDateTime(dateTime, sizeof(dateTime));

    if (subTotalAll >= 500) {
        discount = subTotalAll * 0.10f;
    }

    afterDiscount = subTotalAll - discount;
    gst = afterDiscount * 0.05f;
    finalTotal = afterDiscount + gst;

    printf("\n================= FINAL RECEIPT =================\n");
    printf("Bill No.      : %04d\n", billNo);
    printf("Date & Time   : %s\n", dateTime);
    printf("Customer Name : %s\n", customerName);
    printf("Phone Number  : %s\n", customerPhone);
    printf("-------------------------------------------------\n");
    printf("%-22s %5s %5s %10s\n", "Item", "Price", "Qty", "Subtotal");
    printf("-------------------------------------------------\n");

    for (i = 0; i < orderCount; i++) {
        printf("%-22s %5d %5d %10d\n",
               orders[i].name,
               orders[i].price,
               orders[i].quantity,
               orders[i].subtotal);
    }

    printf("-------------------------------------------------\n");
    printf("Total Items          : %d\n", totalItems);
    printf("Subtotal             : Rs. %.2f\n", (float)subTotalAll);
    printf("Discount (10%% >=500) : -Rs. %.2f\n", discount);
    printf("GST (5%%)             : +Rs. %.2f\n", gst);
    printf("=================================================\n");
    printf("GRAND TOTAL          : Rs. %.2f\n", finalTotal);
    printf("=================================================\n");
    printf("Thank you for ordering, %s!\n", customerName);

    saveReceiptToFile(billNo, dateTime, customerName, customerPhone, orders,
                      orderCount, totalItems, subTotalAll, discount, gst, finalTotal);void viewPastBills(void) {
    FILE *fp;
    int ch;

    fp = fopen("bills.txt", "r");
    if (fp == NULL) {
        printf("\nNo past bills found yet. Place an order first!\n");
        return;
    }

    printf("\n================ PAST BILLS HISTORY ================\n");
    while ((ch = fgetc(fp)) != EOF) {
        putchar(ch);
    }
    printf("====================================================\n");

    fclose(fp);
}
                      
}
