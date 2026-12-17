# Moto Stock Manager 
Lun Olda – CMS403 Software Development 1

A stock management system for a small motorcycle and motorcycle gear shop

## Requirements:
A C compiler such as GCC (tested with GCC via MSYS2 UCRT64 on Windows).

## Compile command:
```
gcc -Wall -Wextra -o StockManagement_LunO StockManagement_LunO.c
```

## Run command:
```
.\StockManagement_LunO.exe 
```

## Menu options:
1. Add item - enter a name, category, quantity and price for a new item
2. Delete item - choose an item by its number and delete it 
3. View all items - opens a list of all items with the number, name, category, quantity and price
4. Update stock - enter the number of an item, choose whether to update quantity or price, enter the new quantity/price
5. View low stock items - warns about the items that are low in stock (quantity less than 5)
6. Value summary - opens a list of all items with their total value (quantity x item price), also shows the value of the whole inventory, the number of items in stock and the number of low stock items (quantity less than 5)
7. Search item - select whether to search by name or number, enter the name/number of the product and it shows its number, name, category, quantity and price (search by name is case-insensitive)
8. Exit - exits the program

## Assumptions and limits:
- Prices are in GBP
- Low stock means quantity less than 5
- Maximum 20 items
- Names of items up to 25 characters
- Names of categories up to 19 characters
- Quantity from 0 to 1000
- Price from 0.01 to 50,000
- **DATA ISN'T SAVED WHEN THE PROGRAM CLOSES**