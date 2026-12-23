COSMETICS INVENTORY MANAGEMENT SYSTEM
======================================

This is a C language project using simple text-file handling.

FILES
-----
main.c                         Main program
products.txt                   Active product records
recycle_bin.txt                Temporarily deleted product records
inventory_report.txt           Generated stock report
Cosmetics_Inventory_Management.cbp  Code::Blocks project file

OPENING IN CODE::BLOCKS
-----------------------
1. Extract the complete ZIP folder.
2. Open Code::Blocks.
3. Select File > Open.
4. Open Cosmetics_Inventory_Management.cbp.
5. Select Build > Build and Run (or press F9).

IMPORTANT
---------
Keep products.txt, recycle_bin.txt and inventory_report.txt in the
same project folder. The Code::Blocks project is configured to use
that folder as the program's working directory, so records are saved
there and remain available the next time you run the program.

If you open main.c as a single file instead of opening the .cbp project,
make sure the program's execution working directory is this folder.

FEATURES
--------
1. Add product
2. View all products
3. Search by ID or product name
4. Update product
5. Delete product: temporary or permanent
6. View recycle bin
7. Restore deleted product
8. Permanently delete a record from recycle bin
9. Sort products by ID, name, price or quantity
10. Low stock alert (quantity 5 or less)
11. Expiry check
12. Generate inventory report

PRODUCT DETAILS
---------------
Product ID
Product Name
Brand
Category
Shade / Variant
Quantity
Purchase Price
Selling Price
Expiry Date (YYYY-MM)

The program saves each product as a text record in products.txt.
Do not type the | character in a product field because it separates
the fields in the saved record.

COMPILE USING GCC
-----------------
gcc -std=c99 -Wall main.c -o cosmetics

The program uses ordinary text files for practice and learning.
