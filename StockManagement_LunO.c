// Stock Management System
// Author: Lun Olda
// Date:   13/12/2026
// Purpose: A console program for a small motorcycle and motorcycle gear shop to record stock items, update stock and identify low-stock items.

#include <stdio.h>  // printf, scanf, fgets, getchar
#include <string.h> // strcmp, strcpy, strcspn
#include <ctype.h>  // tolower for the case-insensitive search

#define MAX_ITEMS 20       // most items the shop can store
#define NAME_LENGTH 26     // max characters in a name, including \0
#define CATEGORY_LENGTH 20 // max characters in a category, including \0
#define LOW_STOCK_LIMIT 5  // quantity below this counts as low stock
#define MIN_QUANTITY 0     // minimum quantity allowed for an item
#define MAX_QUANTITY 1000  // maximum quantity allowed for an item
#define MIN_PRICE 0.01     // minimum price allowed for an item
#define MAX_PRICE 50000.00 // maximum price allowed for an item
#define MENU_MIN 1         // minimum menu option
#define MENU_MAX 8         // maximum menu option

// ---------- Function prototypes ----------
void displayMenu(void);
int addItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount);
int deleteItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount);
void viewAll(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount);
void updateStock(char names[][NAME_LENGTH], int quantities[], double prices[], int itemCount);
void viewLowStock(char names[][NAME_LENGTH], int quantities[], int itemCount);
void valueSummary(char names[][NAME_LENGTH], int quantities[], double prices[], int itemCount);
void exitProgram(void);
void searchItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount);
void clearInput(void);
int readIntInRange(const char prompt[], int min, int max);
double readDoubleInRange(const char prompt[], double min, double max);
void readText(const char prompt[], char buffer[], int maxLength);
int isLowStock(int quantity);
int findByName(char names[][NAME_LENGTH], int itemCount, const char searchName[]);
void toLowercase(char str[]);

// ---------- Main program ----------
int main(void)
{
    char names[MAX_ITEMS][NAME_LENGTH];
    char categories[MAX_ITEMS][CATEGORY_LENGTH];
    int quantities[MAX_ITEMS];
    double prices[MAX_ITEMS];
    int itemCount = 0;
    int choice;

    do
    {
        displayMenu();
        choice = readIntInRange("Enter your choice: ", MENU_MIN, MENU_MAX);
        switch (choice)
        {
        case 1:
            itemCount = addItem(names, categories, quantities, prices, itemCount);
            break;
        case 2:
            itemCount = deleteItem(names, categories, quantities, prices, itemCount);
            break;
        case 3:
            viewAll(names, categories, quantities, prices, itemCount);
            break;
        case 4:
            updateStock(names, quantities, prices, itemCount);
            break;
        case 5:
            viewLowStock(names, quantities, itemCount);
            break;
        case 6:
            valueSummary(names, quantities, prices, itemCount);
            break;
        case 7:
            searchItem(names, categories, quantities, prices, itemCount);
            break;
        case 8:
            exitProgram();
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != MENU_MAX);
    return 0;
}

// ---------- Function definitions ----------

// Function displays the main menu to the user
void displayMenu(void)
{
    printf("\n===== MOTO STOCK MANAGER =====\n");
    printf("1. Add Item\n");
    printf("2. Delete Item\n");
    printf("3. View All Items\n");
    printf("4. Update Stock\n");
    printf("5. View Low Stock Items\n");
    printf("6. Value Summary\n");
    printf("7. Search Item\n");
    printf("8. Exit\n");
}

// Function lets user add an item to the stock
int addItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    if (itemCount >= MAX_ITEMS)
    {
        printf("Cannot add more items. Maximum limit reached.\n");
        return itemCount;
    }

    do
    {
        readText("Enter item name: ", names[itemCount], NAME_LENGTH);
        if (strlen(names[itemCount]) == 0)
        {
            printf("Item name cannot be empty. Please enter a valid item name.\n");
        }
    } while (strlen(names[itemCount]) == 0);

   do
    {
        readText("Enter category name: ", categories[itemCount], CATEGORY_LENGTH);
        if (strlen(categories[itemCount]) == 0)
        {
            printf("Category name cannot be empty. Please enter a valid category name.\n");
        }
    } while (strlen(categories[itemCount]) == 0);

    quantities[itemCount] = readIntInRange("Enter item quantity: ", MIN_QUANTITY, MAX_QUANTITY);
    prices[itemCount] = readDoubleInRange("Enter item price: ", MIN_PRICE, MAX_PRICE);

    itemCount++;
    printf("Item %d added successfully.\n", itemCount);
    return itemCount;
}

// Function lets user delete an item from the stock
int deleteItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    if (itemCount == 0)
    {
        printf("No items to delete.\n");
        return itemCount;
    }
    viewAll(names, categories, quantities, prices, itemCount);
    int searchNumber;
    searchNumber = readIntInRange("Enter the number of the item to delete: ", 1, MAX_ITEMS);
    int index = searchNumber - 1;
    if (index < 0 || index >= itemCount)
    {
        printf("Item not found.\n");
        return itemCount;
    }
    char deletedName[NAME_LENGTH];
    strcpy(deletedName, names[index]);
    for (int i = index; i < itemCount - 1; i++)
    {
        strcpy(names[i], names[i + 1]);
        strcpy(categories[i], categories[i + 1]);
        quantities[i] = quantities[i + 1];
        prices[i] = prices[i + 1];
    }
    itemCount--;
    printf("Item %s deleted successfully.\n", deletedName);
    return itemCount;
}

// Function lets user view all items in the stock
void viewAll(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    if (itemCount == 0)
    {
        printf("No items in stock.\n");
        return;
    }

    printf("\n%-5s %-27s %-20s %-10s %-13s\n", "No.", "Name", "Category", "Quantity", "Price (GBP)");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < itemCount; i++)
    {
        printf("%-5d %-27s %-20s %-10d %-13.2f\n", i + 1, names[i], categories[i], quantities[i], prices[i]);
    }
}

// Function lets user update the quantity or price of an item
void updateStock(char names[][NAME_LENGTH], int quantities[], double prices[], int itemCount)
{
    if (itemCount == 0)
    {
        printf("No items in stock.\n");
        return;
    }
    printf("\n%-5s %-27s %-10s %-13s\n", "No.", "Name", "Quantity", "Price (GBP)");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < itemCount; i++)
    {
        printf("%-5d %-27s %-10d %-13.2f\n", i + 1, names[i], quantities[i], prices[i]);
    }
    int searchNumber;
    searchNumber = readIntInRange("Enter the number of the item to update: ", 1, MAX_ITEMS);
    int index = searchNumber - 1;
    if (index < 0 || index >= itemCount)
    {
        printf("Item not found.\n");
        return;
    }
    int updateChoice;
    updateChoice = readIntInRange("Update quantity or price? (1 for quantity, 2 for price): ", 1, 2);
    if (updateChoice == 1)
    {
        printf("Current quantity of %s: %d\n", names[index], quantities[index]);
        int newQuantity = readIntInRange("Enter new quantity: ", MIN_QUANTITY, MAX_QUANTITY);
        quantities[index] = newQuantity;
    }
    else
    {
        printf("Current price of %s: %.2f GBP\n", names[index], prices[index]);
        double newPrice = readDoubleInRange("Enter new price: ", MIN_PRICE, MAX_PRICE);
        prices[index] = newPrice;
    }
    printf("Stock updated successfully for %s\n", names[index]);
}

// Function lets user view all items that are low in stock
void viewLowStock(char names[][NAME_LENGTH], int quantities[], int itemCount)
{
    if (itemCount == 0)
    {
        printf("No items in stock.\n");
        return;
    }
    int lowStockFound = 0;
    for (int i = 0; i < itemCount; i++)
    {
        if (isLowStock(quantities[i]))
        {
            printf("Warning: %s is low in stock. (Quantity: %d)\n", names[i], quantities[i]);
            lowStockFound = 1;
        }
    }
    if (!lowStockFound)
    {
        printf("No low-stock items found.\n");
    }
}

// Function lets user view the total value of all items in stock, the number of stock items and the number of low-stock items
void valueSummary(char names[][NAME_LENGTH], int quantities[], double prices[], int itemCount)
{
    if (itemCount == 0)
    {
        printf("No items in stock.\n");
        return;
    }

    double totalValue = 0.0;
    int lowStockCount = 0;
    printf("\n%-5s %-27s %-10s %-13s %-13s\n", "No.", "Name", "Quantity", "Price (GBP)", "Value (GBP)");
    printf("-------------------------------------------------------------------------\n");
    for (int i = 0; i < itemCount; i++)
    {
        double itemValue = quantities[i] * prices[i];
        totalValue += itemValue;
        printf("%-5d %-27s %-10d %-13.2f %-13.2f\n", i + 1, names[i], quantities[i], prices[i], itemValue);
        if (isLowStock(quantities[i]))
        {
            lowStockCount++;
        }
    }
    printf("-------------------------------------------------------------------------\n");
    printf("Total value of all items in stock: %.2f GBP\n", totalValue);
    printf("Number of stock items: %d\n", itemCount);
    printf("Number of low-stock items: %d\n", lowStockCount);
}

// Functions lets the user exit the program
void exitProgram(void)
{
    printf("exiting program...\n");
}

// Function lets user search for an item by name or number
void searchItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    if (itemCount == 0)
    {
        printf("No items in stock.\n");
        return;
    }
    int searchChoice;
    searchChoice = readIntInRange("Search by name or number? (1 for name, 2 for number): ", 1, 2);
    int index = -1;
    if (searchChoice == 2)
    {
        int searchNumber;
        searchNumber = readIntInRange("Enter the number of the item to search for: ", 1, MAX_ITEMS);
        if (searchNumber <= itemCount)
        {
            index = searchNumber - 1;
        }
    }
    else
    {
        char searchName[NAME_LENGTH];
        readText("Enter the name of the item to search for: ", searchName, NAME_LENGTH);
        index = findByName(names, itemCount, searchName);
    }
    if (index != -1)
    {
        printf("\nItem found.\n");
        printf("Item number: %d\n", index + 1);
        printf("Name: %s\n", names[index]);
        printf("Category: %s\n", categories[index]);
        printf("Quantity: %d\n", quantities[index]);
        printf("Price: %.2f GBP\n", prices[index]);
    }
    else
    {
        printf("Item not found.\n");
    }
}

// Function clears the input buffer to avoid issues with scanf and fgets
void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

// Function reads an integer from the user within a specified range, with input validation
int readIntInRange(const char prompt[], int min, int max)
{
    int value;
    printf("%s", prompt);
    while (scanf("%d", &value) != 1 || value < min || value > max)
    {
        printf("Invalid input. Please enter a number between %d and %d.\n", min, max);
        clearInput();
    }
    clearInput();
    return value;
}

// Function reads a double from the user within a specified range, with input validation
double readDoubleInRange(const char prompt[], double min, double max)
{
    double value;
    printf("%s", prompt);
    while (scanf("%lf", &value) != 1 || value < min || value > max)
    {
        printf("Invalid input. Please enter a number between %.2f and %.2f.\n", min, max);
        clearInput();
    }
    clearInput();
    return value;
}

// Function reads a line of text from the user, ensuring it does not exceed the specified maximum length
void readText(const char prompt[], char buffer[], int maxLength)
{
    printf("%s", prompt);
    fgets(buffer, maxLength, stdin);
    int newlinePos = strcspn(buffer, "\n");
    if (newlinePos < maxLength - 1)
    {
        buffer[newlinePos] = '\0';
    }
    else
    {
        clearInput();
    }
}

// Function checks if the quantity of an item is below the low stock limit
int isLowStock(int quantity)
{
    if (quantity < LOW_STOCK_LIMIT)
    {
        return 1;
    }
    return 0;
}

// Function searches for an item by name, case-insenstitive
int findByName(char names[][NAME_LENGTH], int itemCount, const char searchName[])
{
    char searchLower[NAME_LENGTH];
    strcpy(searchLower, searchName);
    toLowercase(searchLower);

    for (int i = 0; i < itemCount; i++)
    {
        char currentLower[NAME_LENGTH];
        strcpy(currentLower, names[i]);
        toLowercase(currentLower);

        if (strcmp(currentLower, searchLower) == 0)
        {
            return i;
        }
    }
    return -1;
}

// Function converts a string to lowercase, so that the search is case-insensitive
void toLowercase(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = tolower(str[i]);
    }
}