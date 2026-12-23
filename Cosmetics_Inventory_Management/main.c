/*
    COSMETICS INVENTORY MANAGEMENT SYSTEM
    Beginner-friendly C project using text file handling.

    Files used:
      products.txt       -> active product records
      recycle_bin.txt   -> temporarily deleted records
      inventory_report.txt -> generated inventory report

    Compile:
      gcc main.c -o cosmetics
    Run:
      ./cosmetics

    Product fields are stored as pipe-separated text records.
    Do not enter the | character in any field.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define ACTIVE_FILE "products.txt"
#define BIN_FILE "recycle_bin.txt"
#define REPORT_FILE "inventory_report.txt"
#define LINE_SIZE 1024

typedef struct
{
    int id;
    char name[60];
    char brand[50];
    char category[40];
    char shade[40];
    int quantity;
    float purchasePrice;
    float sellingPrice;
    char expiry[12];       /* Format: YYYY-MM */
} Product;

/* ---------- Common input functions ---------- */

void readLine(const char *prompt, char *value, int size)
{
    size_t length;
    int ch;

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(value, size, stdin) == NULL)
    {
        value[0] = '\0';
        return;
    }

    length = strcspn(value, "\r\n");

    /* Clear extra characters if the entered text is longer than the field. */
    if (value[length] == '\0' && length == (size_t)(size - 1))
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* discard the rest of this input line */
        }
    }

    value[length] = '\0';
}

int readInt(const char *prompt)
{
    char line[100], extra;
    int value;

    while (1)
    {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input. Please enter a whole number.\n");
    }
}

float readFloat(const char *prompt)
{
    char line[100], extra;
    float value;

    while (1)
    {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%f %c", &value, &extra) == 1 && value >= 0)
            return value;

        printf("Invalid input. Please enter a valid non-negative amount.\n");
    }
}

void cleanField(char *value)
{
    /* The pipe character separates fields in the text file. */
    for (int i = 0; value[i] != '\0'; i++)
    {
        if (value[i] == '|')
            value[i] = '-';
    }
}

void pauseScreen(void)
{
    int ch;

    printf("\nPress ENTER to continue...");
    fflush(stdout);

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* wait until the complete line is entered */
    }
}

void printLine(void)
{
    printf("--------------------------------------------------------------------------\n");
}

int compareIgnoreCase(const char *a, const char *b)
{
    while (*a && *b)
    {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* ---------- File and record functions ---------- */

void ensureFilesExist(void)
{
    FILE *fp;

    fp = fopen(ACTIVE_FILE, "a");
    if (fp != NULL) fclose(fp);

    fp = fopen(BIN_FILE, "a");
    if (fp != NULL) fclose(fp);

    fp = fopen(REPORT_FILE, "a");
    if (fp != NULL) fclose(fp);
}

void saveProduct(FILE *fp, Product p)
{
    fprintf(fp, "%d|%s|%s|%s|%s|%d|%.2f|%.2f|%s\n",
            p.id, p.name, p.brand, p.category, p.shade,
            p.quantity, p.purchasePrice, p.sellingPrice, p.expiry);
}

int parseProduct(char *line, Product *p)
{
    char *token;

    token = strtok(line, "|");
    if (token == NULL) return 0;
    p->id = atoi(token);

    token = strtok(NULL, "|");
    if (token == NULL) return 0;
    snprintf(p->name, sizeof(p->name), "%s", token);

    token = strtok(NULL, "|");
    if (token == NULL) return 0;
    snprintf(p->brand, sizeof(p->brand), "%s", token);

    token = strtok(NULL, "|");
    if (token == NULL) return 0;
    snprintf(p->category, sizeof(p->category), "%s", token);

    token = strtok(NULL, "|");
    if (token == NULL) return 0;
    snprintf(p->shade, sizeof(p->shade), "%s", token);

    token = strtok(NULL, "|");
    if (token == NULL) return 0;
    p->quantity = atoi(token);

    token = strtok(NULL, "|");
    if (token == NULL) return 0;
    p->purchasePrice = (float)atof(token);

    token = strtok(NULL, "|");
    if (token == NULL) return 0;
    p->sellingPrice = (float)atof(token);

    token = strtok(NULL, "|\r\n");
    if (token == NULL) return 0;
    snprintf(p->expiry, sizeof(p->expiry), "%s", token);

    return 1;
}

int productExists(int id)
{
    FILE *fp = fopen(ACTIVE_FILE, "r");
    char line[LINE_SIZE];
    Product p;

    if (fp == NULL) return 0;

    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p) && p.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int productExistsInBin(int id)
{
    FILE *fp = fopen(BIN_FILE, "r");
    char line[LINE_SIZE];
    Product p;

    if (fp == NULL) return 0;

    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p) && p.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int getProductById(int id, Product *found)
{
    FILE *fp = fopen(ACTIVE_FILE, "r");
    char line[LINE_SIZE];
    Product p;

    if (fp == NULL) return 0;

    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p) && p.id == id)
        {
            *found = p;
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void displayProduct(Product p)
{
    printLine();
    printf("Product ID       : %d\n", p.id);
    printf("Product Name     : %s\n", p.name);
    printf("Brand            : %s\n", p.brand);
    printf("Category         : %s\n", p.category);
    printf("Shade / Variant  : %s\n", p.shade);
    printf("Quantity         : %d\n", p.quantity);
    printf("Purchase Price   : Rs. %.2f\n", p.purchasePrice);
    printf("Selling Price    : Rs. %.2f\n", p.sellingPrice);
    printf("Expiry (YYYY-MM) : %s\n", p.expiry);
    printLine();
}

void displayTableHeader(void)
{
    printf("%-6s %-20s %-15s %-14s %-8s %-10s\n",
           "ID", "PRODUCT", "BRAND", "CATEGORY", "QTY", "PRICE");
    printLine();
}

void displayTableRow(Product p)
{
    printf("%-6d %-20.20s %-15.15s %-14.14s %-8d Rs.%-7.2f\n",
           p.id, p.name, p.brand, p.category, p.quantity, p.sellingPrice);
}

/* ---------- Product modules ---------- */

void addProduct(void)
{
    Product p;
    FILE *fp;

    printf("\n========== ADD NEW PRODUCT ==========\n");

    p.id = readInt("Enter Product ID: ");
    if (p.id <= 0)
    {
        printf("Product ID must be greater than zero.\n");
        return;
    }

    if (productExists(p.id) || productExistsInBin(p.id))
    {
        printf("This ID already exists in active records or Recycle Bin.\n");
        return;
    }

    readLine("Enter Product Name: ", p.name, sizeof(p.name));
    readLine("Enter Brand Name: ", p.brand, sizeof(p.brand));
    readLine("Enter Category (Lipstick/Skincare/Eye Makeup etc.): ",
             p.category, sizeof(p.category));
    readLine("Enter Shade / Variant: ", p.shade, sizeof(p.shade));

    cleanField(p.name);
    cleanField(p.brand);
    cleanField(p.category);
    cleanField(p.shade);

    p.quantity = readInt("Enter Quantity: ");
    if (p.quantity < 0)
    {
        printf("Quantity cannot be negative.\n");
        return;
    }

    p.purchasePrice = readFloat("Enter Purchase Price: Rs. ");
    p.sellingPrice = readFloat("Enter Selling Price: Rs. ");

    readLine("Enter Expiry Date (YYYY-MM, e.g. 2028-12): ",
             p.expiry, sizeof(p.expiry));
    cleanField(p.expiry);

    fp = fopen(ACTIVE_FILE, "a");
    if (fp == NULL)
    {
        printf("Unable to open product file.\n");
        return;
    }

    saveProduct(fp, p);
    fclose(fp);

    printf("\nProduct added successfully!\n");
}

void viewProducts(void)
{
    FILE *fp = fopen(ACTIVE_FILE, "r");
    char line[LINE_SIZE];
    Product p;
    int count = 0;

    printf("\n================ ACTIVE PRODUCTS ================\n");

    if (fp == NULL)
    {
        printf("No product file found.\n");
        return;
    }

    displayTableHeader();

    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p))
        {
            displayTableRow(p);
            count++;
        }
    }

    fclose(fp);

    if (count == 0)
        printf("No products available.\n");
    else
        printf("\nTotal active product records: %d\n", count);
}

void searchProduct(void)
{
    int choice, id, found = 0;
    char searchName[60], line[LINE_SIZE];
    FILE *fp;
    Product p;

    printf("\n========== SEARCH PRODUCT ==========\n");
    printf("1. Search by Product ID\n");
    printf("2. Search by Product Name\n");
    choice = readInt("Enter choice: ");

    fp = fopen(ACTIVE_FILE, "r");
    if (fp == NULL)
    {
        printf("No records found.\n");
        return;
    }

    if (choice == 1)
    {
        id = readInt("Enter Product ID: ");
        while (fgets(line, sizeof(line), fp))
        {
            if (parseProduct(line, &p) && p.id == id)
            {
                displayProduct(p);
                found = 1;
                break;
            }
        }
    }
    else if (choice == 2)
    {
        readLine("Enter Product Name: ", searchName, sizeof(searchName));
        while (fgets(line, sizeof(line), fp))
        {
            if (parseProduct(line, &p) &&
                strstr(p.name, searchName) != NULL)
            {
                displayProduct(p);
                found = 1;
            }
        }
    }
    else
    {
        printf("Invalid choice.\n");
    }

    fclose(fp);

    if (!found && (choice == 1 || choice == 2))
        printf("Product not found.\n");
}

void updateProduct(void)
{
    int id, found = 0;
    FILE *fp, *temp;
    char line[LINE_SIZE];
    Product p;

    printf("\n========== UPDATE PRODUCT ==========\n");
    id = readInt("Enter Product ID to update: ");

    fp = fopen(ACTIVE_FILE, "r");
    if (fp == NULL)
    {
        printf("No active records found.\n");
        return;
    }

    temp = fopen("products_temp.txt", "w");
    if (temp == NULL)
    {
        fclose(fp);
        printf("Unable to create temporary file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        char copy[LINE_SIZE];
        strcpy(copy, line);

        if (parseProduct(copy, &p) && p.id == id)
        {
            found = 1;
            printf("\nCurrent product details:\n");
            displayProduct(p);

            printf("\nEnter updated details:\n");
            readLine("Product Name: ", p.name, sizeof(p.name));
            readLine("Brand: ", p.brand, sizeof(p.brand));
            readLine("Category: ", p.category, sizeof(p.category));
            readLine("Shade / Variant: ", p.shade, sizeof(p.shade));
            cleanField(p.name);
            cleanField(p.brand);
            cleanField(p.category);
            cleanField(p.shade);

            p.quantity = readInt("Quantity: ");
            if (p.quantity < 0) p.quantity = 0;
            p.purchasePrice = readFloat("Purchase Price: Rs. ");
            p.sellingPrice = readFloat("Selling Price: Rs. ");
            readLine("Expiry Date (YYYY-MM): ", p.expiry, sizeof(p.expiry));
            cleanField(p.expiry);

            saveProduct(temp, p);
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove(ACTIVE_FILE);
        rename("products_temp.txt", ACTIVE_FILE);
        printf("Product updated successfully!\n");
    }
    else
    {
        remove("products_temp.txt");
        printf("Product ID not found.\n");
    }
}

/* ---------- Delete, Recycle Bin and Recovery ---------- */

void deleteProduct(void)
{
    int id, choice, found = 0;
    FILE *fp, *temp, *bin;
    char line[LINE_SIZE];
    Product p;

    printf("\n========== DELETE PRODUCT ==========\n");
    id = readInt("Enter Product ID to delete: ");

    fp = fopen(ACTIVE_FILE, "r");
    if (fp == NULL)
    {
        printf("No active records found.\n");
        return;
    }

    temp = fopen("products_temp.txt", "w");
    if (temp == NULL)
    {
        fclose(fp);
        printf("Unable to create temporary file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        char copy[LINE_SIZE];
        strcpy(copy, line);

        if (parseProduct(copy, &p) && p.id == id)
        {
            found = 1;
            printf("\nProduct selected for deletion:\n");
            displayProduct(p);

            printf("\nChoose deletion type:\n");
            printf("1. Temporary Delete (Move to Recycle Bin)\n");
            printf("2. Permanent Delete (Remove completely)\n");
            choice = readInt("Enter choice: ");

            if (choice == 1)
            {
                bin = fopen(BIN_FILE, "a");
                if (bin == NULL)
                {
                    printf("Unable to open Recycle Bin. Product kept active.\n");
                    saveProduct(temp, p);
                }
                else
                {
                    saveProduct(bin, p);
                    fclose(bin);
                    printf("Product moved to Recycle Bin successfully.\n");
                }
            }
            else if (choice == 2)
            {
                printf("Product permanently deleted.\n");
            }
            else
            {
                printf("Invalid choice. Product kept active.\n");
                saveProduct(temp, p);
            }
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove(ACTIVE_FILE);
        rename("products_temp.txt", ACTIVE_FILE);
    }
    else
    {
        remove("products_temp.txt");
        printf("Product ID not found.\n");
    }
}

void viewRecycleBin(void)
{
    FILE *fp = fopen(BIN_FILE, "r");
    char line[LINE_SIZE];
    Product p;
    int count = 0;

    printf("\n================ RECYCLE BIN ================\n");

    if (fp == NULL)
    {
        printf("Recycle Bin is empty.\n");
        return;
    }

    displayTableHeader();

    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p))
        {
            displayTableRow(p);
            count++;
        }
    }

    fclose(fp);

    if (count == 0)
        printf("Recycle Bin is empty.\n");
    else
        printf("\nTotal deleted records: %d\n", count);
}

void restoreProduct(void)
{
    int id, found = 0;
    FILE *fp, *temp, *active;
    char line[LINE_SIZE];
    Product p;

    printf("\n========== RESTORE PRODUCT ==========\n");
    id = readInt("Enter Product ID to restore: ");

    if (productExists(id))
    {
        printf("This Product ID already exists in active records.\n");
        return;
    }

    fp = fopen(BIN_FILE, "r");
    if (fp == NULL)
    {
        printf("Recycle Bin is empty.\n");
        return;
    }

    temp = fopen("recycle_temp.txt", "w");
    if (temp == NULL)
    {
        fclose(fp);
        printf("Unable to create temporary file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        char copy[LINE_SIZE];
        strcpy(copy, line);

        if (parseProduct(copy, &p) && p.id == id && !found)
        {
            active = fopen(ACTIVE_FILE, "a");
            if (active != NULL)
            {
                saveProduct(active, p);
                fclose(active);
                found = 1;
                printf("Product restored successfully!\n");
            }
            else
            {
                printf("Unable to restore product. Active file error.\n");
                fputs(line, temp);
                found = 1;
            }
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(BIN_FILE);
    rename("recycle_temp.txt", BIN_FILE);

    if (!found)
        printf("Product not found in Recycle Bin.\n");
}

void permanentDeleteFromBin(void)
{
    int id, found = 0;
    FILE *fp, *temp;
    char line[LINE_SIZE];
    Product p;

    printf("\n========== PERMANENTLY DELETE FROM RECYCLE BIN ==========\n");
    id = readInt("Enter Product ID to permanently delete: ");

    fp = fopen(BIN_FILE, "r");
    if (fp == NULL)
    {
        printf("Recycle Bin is empty.\n");
        return;
    }

    temp = fopen("recycle_temp.txt", "w");
    if (temp == NULL)
    {
        fclose(fp);
        printf("Unable to create temporary file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        char copy[LINE_SIZE];
        strcpy(copy, line);

        if (parseProduct(copy, &p) && p.id == id && !found)
        {
            found = 1;
            printf("Product permanently removed from Recycle Bin.\n");
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(BIN_FILE);
    rename("recycle_temp.txt", BIN_FILE);

    if (!found)
        printf("Product ID not found in Recycle Bin.\n");
}

/* ---------- Sorting and stock reports ---------- */

void sortProducts(void)
{
    Product list[500];
    Product p, swap;
    char line[LINE_SIZE];
    int count = 0, choice;

    FILE *fp = fopen(ACTIVE_FILE, "r");
    if (fp == NULL)
    {
        printf("No products available.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) && count < 500)
    {
        if (parseProduct(line, &p))
            list[count++] = p;
    }
    fclose(fp);

    if (count == 0)
    {
        printf("No products available.\n");
        return;
    }

    printf("\n1. Sort by Product ID\n");
    printf("2. Sort by Product Name\n");
    printf("3. Sort by Selling Price (Low to High)\n");
    printf("4. Sort by Quantity (Low to High)\n");
    choice = readInt("Enter choice: ");

    if (choice < 1 || choice > 4)
    {
        printf("Invalid choice.\n");
        return;
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            int shouldSwap = 0;

            if (choice == 1 && list[j].id > list[j + 1].id)
                shouldSwap = 1;
            else if (choice == 2 &&
                     compareIgnoreCase(list[j].name, list[j + 1].name) > 0)
                shouldSwap = 1;
            else if (choice == 3 &&
                     list[j].sellingPrice > list[j + 1].sellingPrice)
                shouldSwap = 1;
            else if (choice == 4 &&
                     list[j].quantity > list[j + 1].quantity)
                shouldSwap = 1;

            if (shouldSwap)
            {
                swap = list[j];
                list[j] = list[j + 1];
                list[j + 1] = swap;
            }
        }
    }

    printf("\n========== SORTED PRODUCTS ==========\n");
    displayTableHeader();
    for (int i = 0; i < count; i++)
        displayTableRow(list[i]);
}

void lowStockAlert(void)
{
    FILE *fp = fopen(ACTIVE_FILE, "r");
    char line[LINE_SIZE];
    Product p;
    int found = 0;

    printf("\n========== LOW STOCK PRODUCTS (5 OR LESS) ==========\n");

    if (fp == NULL)
    {
        printf("No records found.\n");
        return;
    }

    displayTableHeader();
    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p) && p.quantity <= 5)
        {
            displayTableRow(p);
            found++;
        }
    }

    fclose(fp);

    if (found == 0)
        printf("No low-stock products. Stock level is good!\n");
}

int isValidExpiryFormat(const char *date)
{
    return strlen(date) == 7 &&
           isdigit((unsigned char)date[0]) &&
           isdigit((unsigned char)date[1]) &&
           isdigit((unsigned char)date[2]) &&
           isdigit((unsigned char)date[3]) &&
           date[4] == '-' &&
           isdigit((unsigned char)date[5]) &&
           isdigit((unsigned char)date[6]);
}

void expiryCheck(void)
{
    FILE *fp = fopen(ACTIVE_FILE, "r");
    char line[LINE_SIZE], currentMonth[8];
    Product p;
    time_t now = time(NULL);
    struct tm *today = localtime(&now);
    int found = 0;

    if (today == NULL)
    {
        printf("Unable to read system date.\n");
        if (fp) fclose(fp);
        return;
    }

    strftime(currentMonth, sizeof(currentMonth), "%Y-%m", today);

    printf("\n========== EXPIRY CHECK ==========\n");
    printf("Current month: %s\n", currentMonth);

    if (fp == NULL)
    {
        printf("No records found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p) && isValidExpiryFormat(p.expiry))
        {
            if (strcmp(p.expiry, currentMonth) <= 0)
            {
                printf("%d - %s | Expiry: %s | %s\n",
                       p.id, p.name, p.expiry,
                       strcmp(p.expiry, currentMonth) < 0 ? "EXPIRED" : "Expires this month");
                found++;
            }
        }
    }

    fclose(fp);

    if (found == 0)
        printf("No expired or current-month expiry products found.\n");
}

void generateReport(void)
{
    FILE *fp = fopen(ACTIVE_FILE, "r");
    FILE *report = fopen(REPORT_FILE, "w");
    char line[LINE_SIZE];
    Product p;
    int count = 0, totalUnits = 0, lowStock = 0;
    float purchaseValue = 0, sellingValue = 0;

    if (fp == NULL || report == NULL)
    {
        printf("Unable to create report or read product file.\n");
        if (fp) fclose(fp);
        if (report) fclose(report);
        return;
    }

    fprintf(report, "========== COSMETICS INVENTORY REPORT ==========\n");
    fprintf(report, "Generated on: %s", __DATE__);
    fprintf(report, "\n\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (parseProduct(line, &p))
        {
            count++;
            totalUnits += p.quantity;
            purchaseValue += p.quantity * p.purchasePrice;
            sellingValue += p.quantity * p.sellingPrice;
            if (p.quantity <= 5) lowStock++;
        }
    }

    fprintf(report, "Total product types : %d\n", count);
    fprintf(report, "Total units in stock: %d\n", totalUnits);
    fprintf(report, "Low-stock products  : %d\n", lowStock);
    fprintf(report, "Stock purchase value: Rs. %.2f\n", purchaseValue);
    fprintf(report, "Stock selling value : Rs. %.2f\n", sellingValue);
    fprintf(report, "Potential difference: Rs. %.2f\n", sellingValue - purchaseValue);
    fprintf(report, "\nNote: Values are estimates based on current stock.\n");

    fclose(fp);
    fclose(report);

    printf("Inventory report generated successfully in %s\n", REPORT_FILE);
    printf("\n========== INVENTORY SUMMARY ==========\n");
    printf("Total product types : %d\n", count);
    printf("Total stock units   : %d\n", totalUnits);
    printf("Low-stock products  : %d\n", lowStock);
    printf("Purchase value      : Rs. %.2f\n", purchaseValue);
    printf("Selling value       : Rs. %.2f\n", sellingValue);
}

/* ---------- Main menu ---------- */

void showMenu(void)
{
    printf("\n");
    printf("============================================================\n");
    printf("             COSMETICS INVENTORY MANAGEMENT\n");
    printf("============================================================\n");
    printf("  1.  Add New Product\n");
    printf("  2.  View All Products\n");
    printf("  3.  Search Product\n");
    printf("  4.  Update Product\n");
    printf("  5.  Delete Product (Temporary / Permanent)\n");
    printf("  6.  View Recycle Bin\n");
    printf("  7.  Restore Deleted Product\n");
    printf("  8.  Permanently Delete from Recycle Bin\n");
    printf("  9.  Sort Products\n");
    printf(" 10.  Low Stock Alert\n");
    printf(" 11.  Expiry Check\n");
    printf(" 12.  Generate Inventory Report\n");
    printf(" 13.  Exit\n");
    printf("============================================================\n");
}

int main(void)
{
    int choice;

    ensureFilesExist();

    printf("\nWelcome to Cosmetics Inventory Management System!\n");

    do
    {
        showMenu();
        choice = readInt("Enter your choice: ");
        if (feof(stdin))
            break;

        switch (choice)
        {
            case 1:
                addProduct();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                updateProduct();
                break;
            case 5:
                deleteProduct();
                break;
            case 6:
                viewRecycleBin();
                break;
            case 7:
                restoreProduct();
                break;
            case 8:
                permanentDeleteFromBin();
                break;
            case 9:
                sortProducts();
                break;
            case 10:
                lowStockAlert();
                break;
            case 11:
                expiryCheck();
                break;
            case 12:
                generateReport();
                break;
            case 13:
                printf("\nThank you for using Cosmetics Inventory Management System!\n");
                break;
            default:
                printf("Invalid choice. Please select from 1 to 13.\n");
        }

        if (choice != 13)
            pauseScreen();

    } while (choice != 13);

    return 0;
}
