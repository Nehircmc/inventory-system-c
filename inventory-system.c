#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100 // Maximum number of products that can be stored

// Define a struct to hold product information
struct Product {
    int id;
    char name[50];
    char unit[50];
    int quantity;
};

// Function prototypes
void loadProducts(struct Product products[], int *num_products);
void saveProducts(struct Product products[], int num_products);
void addProduct(struct Product products[], int *num_products);
void updateProduct(struct Product products[], int num_products);
void searchProduct(struct Product products[], int num_products);
void listProducts(struct Product products[], int num_products);
void increaseQuantity(struct Product products[], int num_products);
void decreaseQuantity(struct Product products[], int num_products);

int main() {
    struct Product products[MAX_PRODUCTS]; // Array of products
    int num_products = 0; // Number of products currently in the array
    int choice;

    // Load products from file
    loadProducts(products, &num_products);

    while (1) {
        printf("\nMenu:\n");
        printf("1. Add a product\n");
        printf("2. Update a product\n");
        printf("3. Search for a product with name\n");
        printf("4. Increase Quantity of a product\n");
        printf("5. Decrease Quantity of a product\n");
        printf("6. List all products\n");
        printf("7. Exit / Quit the program\n");
        printf("Enter your choice (1-6): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct(products, &num_products);
                break;
            case 2:
                updateProduct(products, num_products);
                break;
            case 3:
                searchProduct(products, num_products);
                break;
            case 4:
                increaseQuantity(products, num_products);
                break;
            case 5:
                decreaseQuantity(products, num_products);
                break;
            case 6:
                listProducts(products, num_products);
                break;
            case 7:
                saveProducts(products, num_products);
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void loadProducts(struct Product products[], int *num_products) {
    FILE *fp;
    char filename[] = "products.txt";
    char line[200];
    char *token;

    fp = fopen(filename, "r");

    // ❗ DOSYA YOKSA: SİSTEMİ BOŞ BAŞLAT
    if (fp == NULL) {
        printf("No existing data file found. Starting with empty inventory.\n");
        *num_products = 0;
        return;
    }

    while (fgets(line, 200, fp) != NULL) {
        token = strtok(line, ",");
        products[*num_products].id = atoi(token);

        token = strtok(NULL, ",");
        strcpy(products[*num_products].name, token);

        token = strtok(NULL, ",");
        strcpy(products[*num_products].unit, token);

        token = strtok(NULL, ",");
        products[*num_products].quantity = atoi(token);

        (*num_products)++;
    }

    fclose(fp);
}

void saveProducts(struct Product products[], int num_products) {
    FILE *fp;
    char filename[] = "products.txt";

    // Open file for writing
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return;
    }

    // Write product informations to file
    for (int i = 0; i < num_products; i++) {
        fprintf(fp, "%d,%s,%s,%d\n", products[i].id, products[i].name, products[i].unit, products[i].quantity);
    }

    // Close file
    fclose(fp);
}

void addProduct(struct Product products[], int *num_products) {
    if (*num_products >= MAX_PRODUCTS) {
        printf("Cannot add more products. Inventory is full.\n");
        return;
    }

    printf("Enter product id: ");
    scanf("%d", &products[*num_products].id);
    printf("Enter name of the product: ");
    scanf("%s", products[*num_products].name);
    printf("Enter the unit: ");
    scanf("%s", products[*num_products].unit);
    printf("Enter the quantity: ");
    scanf("%d", &products[*num_products].quantity);
    printf("product inserted successfully.\n");
    

    (*num_products)++;
}

void updateProduct(struct Product products[], int num_products) {
    int id, choice;
    printf("Enter the product number to update: ");
    scanf("%d", &id);

    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) //
        {
            printf("Product found. Which field would you like to update?\n");
            printf("1. Id\n");
            printf("2. Name\n");
            printf("3. Unit\n");
            printf("4. Quantity\n");
            printf("Enter your choice (1-4): ");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    printf("Enter new product id: ");
                    scanf("%d", &products[i].id);
                    break;
                case 2:
                    printf("Enter new name of the product: ");
                    scanf("%s", products[i].name);
                    break;
                case 3:
                    printf("Enter the new unit: ");
                    scanf("%s", products[i].unit);
                    break;
                case 4:
                    printf("Enter the new quantity: ");
                    scanf("%d", &products[i].quantity);
                    break;
                default:
                    printf("Invalid choice.\n");
                    return;
            }

            printf("Product updated successfully.\n");
            return;
        }
    }

    printf("Product with id %d not found.\n", id);
}



void searchProduct(struct Product products[], int num_products) {
    char name[50];
    int found = 0; // 1 if a match is found, 0 otherwise

    printf("Enter the product name to search: ");
    scanf("%s", name);

    printf("Matching Products :\n");

    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product found: ID: %d, Name: %s, Unit: %s, Quantity: %d\n", products[i].id, products[i].name, products[i].unit, products[i].quantity);
            found = 1; // At least one match found
        }
    }

    if (!found) {
        printf("Product with name '%s' not found.\n", name);
    }
}



void listProducts(struct Product products[], int num_products) {
    printf("======= List of all Products =======\n");
    printf("%-20s %-30s %-30s %-20s\n", "ID", "Name", "Unit", "Quantity");
    
    for (int i = 0; i < num_products; i++) {
        printf("%-20d %-30s %-30s %-20d\n", products[i].id, products[i].name, products[i].unit, products[i].quantity); 
    }
}
void increaseQuantity(struct Product products[], int num_products) {
    int id, quantity;
    printf("Enter the product number to update : "); 
    scanf("%d", &id);
    printf("Enter the increment quantity : ");
    scanf("%d", &quantity);

    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            products[i].quantity += quantity; // increment quantity
            printf("New quantity of %s: %d\n", products[i].name, products[i].quantity);
            return;
        }
    } 

    printf("Product with id %d not found.\n", id);
}

void decreaseQuantity(struct Product products[], int num_products) {
    int id, quantity;
    printf("Enter the product id to decrease quantity: ");
    scanf("%d", &id);
    printf("Enter the decrement quantity: ");
    scanf("%d", &quantity);

    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            if (products[i].quantity >= quantity) {
                products[i].quantity -= quantity;
                printf("New quantity of %s: %d\n", products[i].name, products[i].quantity);
            } else {
                printf("Not enough stock to decrease by %d.\n", quantity); 
            }
            return;
        }
    }

    printf("Product with id %d not found.\n", id);
}
