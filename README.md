# Inventory Management System (C Language)

This is a console-based Inventory Management System written in C.  
The project allows users to manage product records using file handling.

---

##  Features

- Add new products
- Update existing products
- Search products by name
- Increase product quantity
- Decrease product quantity
- List all products
- Save data to file (`products.txt`)
- Load data from file at startup

---

## Concepts Used

- C Programming Language
- Structures (struct)
- File Handling (fopen, fclose, fgets, fprintf)
- String manipulation (strcpy, strcmp, strtok)
- Arrays
- Menu-driven program design

---

## File Structure

- `main.c` → Main program code
- `products.txt` → Data storage file (auto-created if not exists)

---

##  How to Run

Compile the program using GCC:

```bash
gcc main.c -o inventory
./inventory