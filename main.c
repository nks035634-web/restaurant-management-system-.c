#include <stdio.h>
#include "menu.h"

int main() {
    struct OrderItem orders[MAX_ORDERS];
    char customerName[50];
    char customerPhone[20];
    int choice;
    int orderCount, totalItems, subTotalAll;
    char more;

    while (1) {
        printf("\n====================================\n");
        printf("   RESTAURANT MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. New Order\n");
        printf("2. View Past Bills\n");
        printf("3. Exit\n");
        printf("Enter your choice (1-3): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); /* Clear newline before fgets */

        if (choice == 1) {
            orderCount = 0;
            totalItems = 0;
            subTotalAll = 0;
            more = 'y';

            printf("\nEnter customer name: ");
            fgets(customerName, sizeof(customerName), stdin);
            trimNewline(customerName);

            printf("Enter phone number : ");
            fgets(customerPhone, sizeof(customerPhone), stdin);
            trimNewline(customerPhone);

            while (more == 'y' || more == 'Y') {
                placeOrder(orders, &orderCount, &totalItems, &subTotalAll);
                printf("\nOrder another item? (y/n): ");
                scanf(" %c", &more);
            }

            printReceipt(customerName, customerPhone, orders, orderCount, totalItems, subTotalAll);
        } else if (choice == 2) {
            viewPastBills();
        } else if (choice == 3) {
            printf("\nThank you for using Restaurant Management System!\n");
            break;
        } else {
            printf("Invalid choice! Please select 1-3.\n");
        }
    }

    return 0;
}
