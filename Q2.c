#include <stdio.h>

#define MAX_PRODUCTS 4
#define MAX_CART 10

// Function declarations //
void customerInfo(char name[], char cnic[]);
void displayInventory(int codes[], int stock[], int prices[]);
void addToCart(int codes[], int stock[], int prices[], int cartCodes[], int cartQty[], int *cartCount);
void displayTotalBill(int cartCodes[], int cartQty[], int prices[], int cartCount, float *finalBill);
void showInvoice(char name[], char cnic[], float totalBill);

int main() {
    int productCodes[MAX_PRODUCTS] = {1, 2, 3, 4};
    int stock[MAX_PRODUCTS] = {50, 10, 20, 8};
    int prices[MAX_PRODUCTS] = {100, 200, 300, 150};

    int cartCodes[MAX_CART];
    int cartQty[MAX_CART];
    int cartCount = 0;
    float finalBill = 0;

    char name[50], cnic[20];
    int choice;

    do {
        printf("\n===== Supermarket Inventory System =====\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                customerInfo(name, cnic);
                break;
            case 2:
                displayInventory(productCodes, stock, prices);
                break;
            case 3:
                addToCart(productCodes, stock, prices, cartCodes, cartQty, &cartCount);
                break;
            case 4:
                displayTotalBill(cartCodes, cartQty, prices, cartCount, &finalBill);
                break;
            case 5:
                showInvoice(name, cnic, finalBill);
                break;
            case 6:
                printf("Exiting system... Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}

// Function to input customer information
void customerInfo(char name[], char cnic[]) {
    printf("\nEnter customer name: ");
    scanf(" %[^\n]", name);
    printf("Enter CNIC number: ");
    scanf(" %[^\n]", cnic);
    printf("Customer information recorded successfully!\n");
}

// Function to display inventory
void displayInventory(int codes[], int stock[], int prices[]) {
    printf("\n--- Current Inventory ---\n");
    printf("Code\tQuantity\tPrice\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        printf("%03d\t%d\t\t%d\n", codes[i], stock[i], prices[i]);
    }
}

// Function to add item to cart //
void addToCart(int codes[], int stock[], int prices[], int cartCodes[], int cartQty[], int *cartCount) {
    int code, qty, found = 0;

    printf("\nEnter product code to add to cart: ");
    scanf("%d", &code);

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (codes[i] == code) {
            found = 1;
            printf("Enter quantity: ");
            scanf("%d", &qty);

            if (qty > stock[i]) {
                printf("Not enough stock available!\n");
                return;
            }

            cartCodes[*cartCount] = code;
            cartQty[*cartCount] = qty;
            (*cartCount)++;

            stock[i] -= qty;  // Update inventory
            printf("Item added to cart successfully.\n");
            return;
        }
    }

    if (!found)
        printf("Invalid product code.\n");
}

// Function to calculate total bill //
void displayTotalBill(int cartCodes[], int cartQty[], int prices[], int cartCount, float *finalBill) {
    *finalBill = 0;
    printf("\n--- Cart Summary ---\n");
    for (int i = 0; i < cartCount; i++) {
        int price = prices[cartCodes[i] - 1];
        int total = price * cartQty[i];
        printf("Product %03d | Qty: %d | Subtotal: %d\n", cartCodes[i], cartQty[i], total);
        *finalBill += total;
    }

    printf("\nTotal Bill (without discount): %.2f\n", *finalBill);

    char promo[10];
    printf("Do you have a promocode? (yes/no): ");
    scanf("%s", promo);

    if (promo[0] == 'y' || promo[0] == 'Y') {
        char code[10];
        printf("Enter promocode: ");
        scanf("%s", code);
        if (code[0] == 'E' && code[1] == 'i' && code[2] == 'd') {
            float discount = *finalBill * 0.25;
            *finalBill -= discount;
            printf("Discount applied! 25%% off.\n");
        } else {
            printf("Invalid promocode.\n");
        }
    }

    printf("Final Bill: %.2f\n", *finalBill);
}

// Function to show invoice //
void showInvoice(char name[], char cnic[], float totalBill) {
    printf("\n===== Invoice =====\n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    printf("Total Bill (with/without discount): %.2f\n", totalBill);
    printf("====================\n");
}
