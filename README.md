# Restaurant Management System (C)

A modular console-based restaurant ordering and billing system written in C.

## Features
- 3 Food Categories: South Indian, North Indian, and Nepali
- Multi-item ordering with combined billing
- Automatic 10% discount on orders of Rs. 500 or more
- 5% GST calculation
- Customer name, phone number, auto-incrementing bill number, and date/time stamp
- Saves receipts permanently to `bills.txt`
- View past bills directly from the main menu

## Files
- `main.c` – Main menu loop and user input handling
- `menu.h` – Struct definitions and function declarations
- `menu.c` – Menu display, billing logic, and file handling

## How to Compile & Run
### Using GCC
gcc main.c menu.c -o restaurant
./restaurant

### Using Dev-C++
Open the project containing `main.c`, `menu.c`, and `menu.h`, press **Ctrl + F11** (Rebuild All), and then **F10** (Run).
