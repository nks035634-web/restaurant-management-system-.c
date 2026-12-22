#ifndef MENU_H
#define MENU_H

#define MAX_ORDERS 50

struct OrderItem {
    const char *name;
    int price;
    int quantity;
    int subtotal;
};

void trimNewline(char str[]);
int getNextBillNumber(void);
void getCurrentDateTime(char buffer[], int size);
void displayCategory(int category, const char *items[], int prices[], int count);
int placeOrder(struct OrderItem orders[], int *orderCount, int *totalItems, int *subTotalAll);
void saveReceiptToFile(int billNo, const char dateTime[], const char customerName[],
                       const char customerPhone[], struct OrderItem orders[],
                       int orderCount, int totalItems, int subTotalAll,
                       float discount, float gst, float finalTotal);
void printReceipt(const char customerName[], const char customerPhone[],
                  struct OrderItem orders[], int orderCount, int totalItems, int subTotalAll);
                 void viewPastBills(void); 

#endif
