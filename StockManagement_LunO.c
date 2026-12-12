/*
 * Stock Management System
 * Author: Lun Olda
 * Date:   12/12/2026
 * Purpose: A console program for a small motorcycle and motorcycle gear shop to record stock items, update stock and identify low-stock items.
 */
#include <stdio.h> /* printf, scanf, fgets, getchar */
#include <string.h> /* strcmp, strcpy, strcspn */
#include <ctype.h> /* tolower for the case-insensitive search */

#define MAX_ITEMS 20  /* most items the shop can store */
#define NAME_LENGTH 50 /* max characters in a name, including \0 */
#define CATEGORY_LENGTH 20 /* max characters in a category, including \0 */
#define LOW_STOCK_LIMIT 5 /* quantity below this counts as low stock */
#define MIN_QUANTITY 0 /* minimum quantity allowed for an item */
#define MAX_QUANTITY 1000 /* maximum quantity allowed for an item */
#define MIN_PRICE 0.01 /* minimum price allowed for an item */
#define MAX_PRICE 50000.00 /* maximum price allowed for an item */
#define MENU_MIN 1 /* minimum menu option */
#define MENU_MAX 8 /* maximum menu option */

/* ---------- Function prototypes ---------- */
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

/* ---------- Main program ---------- */
int main(void)
{
    char names[MAX_ITEMS][NAME_LENGTH];
    char categories[MAX_ITEMS][CATEGORY_LENGTH];
    int quantities[MAX_ITEMS];
    double prices[MAX_ITEMS];
    int itemCount = 0;
    int choice;

    displayMenu();
    return 0;
}

/* ---------- Function definitions ---------- */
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

int addItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    printf("add item not built yet\n");
    return itemCount;
}

int deleteItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    printf("delete item not built yet\n");
    return itemCount;
}

void viewAll(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    printf("view all not built yet\n");
}

void updateStock(char names[][NAME_LENGTH], int quantities[], double prices[], int itemCount)
{
    printf("update stock not built yet\n");
}

void viewLowStock(char names[][NAME_LENGTH], int quantities[], int itemCount)
{
    printf("view low stock not built yet\n");
}

void valueSummary(char names[][NAME_LENGTH], int quantities[], double prices[], int itemCount)
{
    printf("value summary not built yet\n");
}

void exitProgram(void)
{
    printf("exiting program...\n");
}

void searchItem(char names[][NAME_LENGTH], char categories[][CATEGORY_LENGTH], int quantities[], double prices[], int itemCount)
{
    printf("search item not built yet\n");
}

void clearInput(void)
{ 
    printf("clear input not built yet\n");
}

int readIntInRange(const char prompt[], int min, int max)
{
    printf("read int in range not built yet\n");
    return 0;
}

double readDoubleInRange(const char prompt[], double min, double max)
{
    printf("read double in range not built yet\n");
    return 0.0;
}

void readText(const char prompt[], char buffer[], int maxLength)
{
    printf("read text not built yet\n");
}

int isLowStock(int quantity)
{
    printf("is low stock not built yet\n");
    return 0;
}

int findByName(char names[][NAME_LENGTH], int itemCount, const char searchName[])
{
    printf("find by name not built yet\n");
    return -1;
}

void toLowercase(char str[])
{
    printf("to lowercase not built yet\n");
}