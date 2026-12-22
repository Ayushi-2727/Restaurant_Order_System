#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

// Global database connection
MYSQL *conn;

// Function declarations

void connectDB(void);
void clearInput(void);

void loadMenu(void);
void displayMenu(void);
void searchMenuItem(void);
void addMenuItem(void);
void updateMenuPrice(void);
void showMenuByPrice(void);

void orderMenu(void);

void loadKitchenOrders(void);
void displayOrders(void);
void serveNext(MYSQL *conn);
void freeQueue(void);

void salesReport(MYSQL *conn);

void clearUndoStack(void);


// DATABASE CONNECTION

void connectDB(void)
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        exit(1);
    }

    if (mysql_real_connect(conn, "127.0.0.1",
                           "collegeuser", "college123",
                           "RESTAURANT", 3306,
                           NULL, 0) == NULL)
    {
        printf("Connection failed: %s\n",
               mysql_error(conn));

        mysql_close(conn);
        exit(1);
    }

    printf("Database connected successfully!\n");
}


// CLEAR INPUT BUFFER

void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}


// MAIN FUNCTION

int main(void)
{
    int choice;

    connectDB();

    loadMenu();
    loadKitchenOrders();

    do
    {
        printf("\n===== RESTAURANT ORDER MANAGEMENT =====\n");

        printf("1. Display Menu\n");
        printf("2. Search Menu Item\n");
        printf("3. Sort Menu by Price\n");
        printf("4. Add Menu Item\n");
        printf("5. Update Menu Price\n");
        printf("6. Take Customer Order\n");
        printf("7. Display Kitchen Orders\n");
        printf("8. Serve Next Order\n");
        printf("9. Sales Report\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            clearInput();
            continue;
        }

        clearInput();

        switch (choice)
        {
            case 1:
                displayMenu();
                break;

            case 2:
                searchMenuItem();
                break;

            case 3:
                showMenuByPrice();
                break;

            case 4:
                addMenuItem();
                break;

            case 5:
                updateMenuPrice();
                break;

            case 6:
                orderMenu();
                break;

            case 7:
                displayOrders();
                break;

            case 8:
                serveNext(conn);
                break;

            case 9:
                salesReport(conn);
                break;

            case 0:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);

    // Free allocated memory
    freeQueue();
    clearUndoStack();

    mysql_close(conn);

    printf("Database disconnected.\n");

    return 0;
}
