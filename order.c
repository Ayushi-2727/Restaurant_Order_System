#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

extern MYSQL *conn;
void displayMenu(void);

struct MenuItem // Same structure as menu.c
{
    int item_code;
    char name[50];
    float price;
    char category[30];
};

extern struct MenuItem menu[];
extern int menuCount;

int binarySearchMenu(int code);

struct OrderItem // Order linked list
{
    int item_code;
    char name[50];
    int quantity;
    float price;
    struct OrderItem *next;
};

int pushUndo(int code, int qty);
void undoLastAdd(struct OrderItem **head);
void clearUndoStack(void);

int addOrder(int id); // Kitchen queue function


void addItem(struct OrderItem **head, int code, int qty)
{
    int index;
    struct OrderItem *temp;
    struct OrderItem *newNode;

    index = binarySearchMenu(code);

    if (index == -1)
    {
        printf("Item not found!\n");
        return;
    }

    if (qty <= 0)
    {
        printf("Invalid quantity!\n");
        return;
    }

    temp = *head;

    // Check whether item already exists
    while (temp != NULL)
    {
        if (temp->item_code == code)
        {
            if (pushUndo(code, qty) == 0)
            {
                printf("Unable to save undo operation!\n");
                return;
            }

            temp->quantity += qty;

            printf("Quantity updated successfully!\n");
            return;
        }

        temp = temp->next;
    }

    newNode = malloc(sizeof(struct OrderItem));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->item_code = code;
    strcpy(newNode->name, menu[index].name);
    newNode->quantity = qty;
    newNode->price = menu[index].price;
    newNode->next = NULL;

    if (pushUndo(code, qty) == 0)
    {
        free(newNode);
        printf("Unable to save undo operation!\n");
        return;
    }

    if (*head == NULL) // Insert item at end
    {
        *head = newNode;
    }
    else
    {
        temp = *head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("Item added successfully!\n");
}


void displayOrder(struct OrderItem *head)
{
    float total = 0;
    float amount;

    if (head == NULL)
    {
        printf("Order is empty!\n");
        return;
    }

    printf("\nCODE\tNAME\t\tQTY\tPRICE\tAMOUNT\n");

    while (head != NULL)
    {
        amount = head->price * head->quantity;

        printf("%d\t%-15s\t%d\t%.2f\t%.2f\n",
               head->item_code,
               head->name,
               head->quantity,
               head->price,
               amount);

        total += amount;
        head = head->next;
    }

    printf("\nTotal Bill = %.2f\n", total);
}


float calculateBill(struct OrderItem *head)
{
    float total = 0;

    while (head != NULL)
    {
        total += head->price * head->quantity;
        head = head->next;
    }

    return total;
}


void freeOrder(struct OrderItem *head)
{
    struct OrderItem *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}


int placeOrder(MYSQL *conn, int tableNo, struct OrderItem *head)  // PLACE ORDER IN DATABASE
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    struct OrderItem *temp;

    int orderID;
    char query[300];

    float total;

    if (head == NULL)
    {
        printf("Order is empty!\n");
        return 0;
    }

    total = calculateBill(head);

    if (mysql_query(conn, "START TRANSACTION") != 0)
    {
        printf("Transaction failed: %s\n", mysql_error(conn));
        return 0;
    }

    // Generate next order ID
    if (mysql_query(conn,
        "SELECT IFNULL(MAX(ORDER_ID), 0) + 1 FROM ORDERS") != 0)
    {
        mysql_query(conn, "ROLLBACK");
        return 0;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        mysql_query(conn, "ROLLBACK");
        return 0;
    }

    row = mysql_fetch_row(result);
    orderID = atoi(row[0]);

    mysql_free_result(result);

    snprintf(query, sizeof(query),
             "INSERT INTO ORDERS "
             "(ORDER_ID, TABLE_NO, TOTAL, STATUS, ORDER_DATE) "
             "VALUES (%d, %d, %.2f, 'PLACED', NOW())",
             orderID, tableNo, total);

    if (mysql_query(conn, query) != 0)
    {
        printf("Order insertion failed: %s\n", mysql_error(conn));
        mysql_query(conn, "ROLLBACK");
        return 0;
    }

    temp = head; // Inserts order items

    while (temp != NULL)
    {
        snprintf(query, sizeof(query),
                 "INSERT INTO ORDER_ITEMS "
                 "(ORDER_ID, ITEM_CODE, QUANTITY, PRICE) "
                 "VALUES (%d, %d, %d, %.2f)",
                 orderID,
                 temp->item_code,
                 temp->quantity,
                 temp->price);

        if (mysql_query(conn, query) != 0)
        {
            printf("Item insertion failed: %s\n", mysql_error(conn));
            mysql_query(conn, "ROLLBACK");
            return 0;
        }

        temp = temp->next;
    }

    if (mysql_query(conn, "COMMIT") != 0)  // Save transaction
    {
        printf("Commit failed: %s\n", mysql_error(conn));
        mysql_query(conn, "ROLLBACK");
        return 0;
    }

    printf("\nOrder placed successfully!\n");
    printf("Order ID: %d\n", orderID);
    printf("Table Number: %d\n", tableNo);
    printf("Total: %.2f\n", total);

    // Add order to kitchen queue
    if (addOrder(orderID) == 0)
    {
        printf("Warning: Order saved, but kitchen queue update failed.\n");
    }

    clearUndoStack();
    freeOrder(head);

    return 1;
}

void orderMenu(void)
{
    struct OrderItem *head = NULL;

    int choice;
    int code;
    int qty;
    int tableNo;
    int result;

    printf("\nEnter table number: ");

    if (scanf("%d", &tableNo) != 1 || tableNo <= 0)
    {
        printf("Invalid table number!\n");

        while (getchar() != '\n');
        return;
    }

    while (1)
    {
        printf("\n===== CUSTOMER ORDER =====\n");
        printf("1. Display Menu\n");
        printf("2. Add Item\n");
        printf("3. Undo Last Add\n");
        printf("4. Display Order and Bill\n");
        printf("5. Place Order\n");
        printf("0. Back\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                displayMenu();
                break;

            case 2:
                printf("Enter item code: ");

                if (scanf("%d", &code) != 1)
                {
                    printf("Invalid code!\n");
                    while (getchar() != '\n');
                    break;
                }

                printf("Enter quantity: ");

                if (scanf("%d", &qty) != 1)
                {
                    printf("Invalid quantity!\n");
                    while (getchar() != '\n');
                    break;
                }

                addItem(&head, code, qty);
                break;

            case 3:
                undoLastAdd(&head);
                break;

            case 4:
                displayOrder(head);
                break;

            case 5:
                result = placeOrder(conn, tableNo, head);

                if (result == 1)
                {
                    head = NULL;
                    return;
                }

                break;

            case 0:
                freeOrder(head);
                clearUndoStack();

                printf("Order cancelled.\n");
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}
