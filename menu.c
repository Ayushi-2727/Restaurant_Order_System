#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define MAX_MENU 100

extern MYSQL *conn;

struct MenuItem
{
    int item_code;
    char name[50];
    float price;
    char category[30];
};

struct MenuItem menu[MAX_MENU];
int menuCount = 0;


void clearMenuInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readLine(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}


int binarySearchMenu(int code)
{
    int low = 0;
    int high = menuCount - 1;
    int mid;

    while (low <= high)
    {
        mid = (low + high) / 2;

        if (menu[mid].item_code == code)
            return mid;

        else if (menu[mid].item_code < code)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return -1;
}


void loadMenu(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    menuCount = 0;

    if (mysql_query(conn, "SELECT * FROM MENU ORDER BY ITEM_CODE") != 0)
    {
        printf("Error loading menu: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
        return;

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        if (menuCount >= MAX_MENU)
            break;

        menu[menuCount].item_code = atoi(row[0]);

        strcpy(menu[menuCount].name, row[1]);

        menu[menuCount].price = atof(row[2]);

        strcpy(menu[menuCount].category, row[3]);

        menuCount++;
    }

    mysql_free_result(result);
}



void displayMenu(void)
{
    int i;

    if (menuCount == 0)
    {
        printf("Menu is empty!\n");
        return;
    }

    printf("\nCODE\tNAME\t\tPRICE\tCATEGORY\n");

    for (i = 0; i < menuCount; i++)
    {
        printf("%d\t%-15s\t%.2f\t%s\n",
               menu[i].item_code,
               menu[i].name,
               menu[i].price,
               menu[i].category);
    }
}


void searchMenuItem(void)
{
    int code;
    int index;

    printf("Enter item code: ");
    scanf("%d", &code);
    clearMenuInput();

    index = binarySearchMenu(code);

    if (index == -1)
    {
        printf("Item not found!\n");
    }
    else
    {
        printf("\nItem found!\n");
        printf("Code: %d\n", menu[index].item_code);
        printf("Name: %s\n", menu[index].name);
        printf("Price: %.2f\n", menu[index].price);
        printf("Category: %s\n", menu[index].category);
    }
}


void addMenuItem(void)
{
    struct MenuItem item;
    char query[400];
    char safeName[101];
    char safeCategory[61];
    int i;

    if (menuCount >= MAX_MENU)
    {
        printf("Menu is full!\n");
        return;
    }

    printf("Enter item code: ");
    if (scanf("%d", &item.item_code) != 1)
    {
        printf("Invalid code!\n");
        clearMenuInput();
        return;
    }
    clearMenuInput();

    if (binarySearchMenu(item.item_code) != -1)
    {
        printf("Item code already exists!\n");
        return;
    }

    printf("Enter item name: ");
    readLine(item.name, sizeof(item.name));

    printf("Enter price: ");
    if (scanf("%f", &item.price) != 1 || item.price < 0)
    {
        printf("Invalid price!\n");
        clearMenuInput();
        return;
    }
    clearMenuInput();

    printf("Enter category: ");
    readLine(item.category, sizeof(item.category));

    mysql_real_escape_string(conn, safeName,
                             item.name, strlen(item.name));

    mysql_real_escape_string(conn, safeCategory,
                             item.category, strlen(item.category));

    snprintf(query, sizeof(query),
             "INSERT INTO MENU "
             "(ITEM_CODE, NAME, PRICE, CATEGORY) "
             "VALUES (%d, '%s', %.2f, '%s')",
             item.item_code, safeName,
             item.price, safeCategory);

    if (mysql_query(conn, query) != 0)
    {
        printf("Unable to add item: %s\n", mysql_error(conn));
        return;
    }

    i = menuCount - 1;

    while (i >= 0 && menu[i].item_code > item.item_code)
    {
        menu[i + 1] = menu[i];
        i--;
    }

    menu[i + 1] = item;
    menuCount++;

    printf("Menu item added successfully!\n");
}


void updateMenuPrice(void)
{
    int code;
    int index;
    float price;
    char query[200];

    printf("Enter item code: ");
    if (scanf("%d", &code) != 1)
    {
        printf("Invalid code!\n");
        clearMenuInput();
        return;
    }
    clearMenuInput();

    index = binarySearchMenu(code);

    if (index == -1)
    {
        printf("Item not found!\n");
        return;
    }

    printf("Enter new price: ");
    if (scanf("%f", &price) != 1 || price < 0)
    {
        printf("Invalid price!\n");
        clearMenuInput();
        return;
    }
    clearMenuInput();

    snprintf(query, sizeof(query),
             "UPDATE MENU SET PRICE = %.2f "
             "WHERE ITEM_CODE = %d",
             price, code);

    if (mysql_query(conn, query) != 0)
    {
        printf("Update failed: %s\n", mysql_error(conn));
        return;
    }

    menu[index].price = price;

    printf("Price updated successfully!\n");
}


void showMenuByPrice(void)
{
    struct MenuItem temp[MAX_MENU];
    struct MenuItem t;
    int i, j;

    if (menuCount == 0)
    {
        printf("Menu is empty!\n");
        return;
    }

    for (i = 0; i < menuCount; i++)
    {
        temp[i] = menu[i];
    }

    for (i = 0; i < menuCount - 1; i++)
    {
        for (j = 0; j < menuCount - i - 1; j++)
        {
            if (temp[j].price > temp[j + 1].price)
            {
                t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    printf("\nMENU SORTED BY PRICE\n");
    printf("CODE\tNAME\t\tPRICE\n");

    for (i = 0; i < menuCount; i++)
    {
        printf("%d\t%-15s\t%.2f\n",
               temp[i].item_code,
               temp[i].name,
               temp[i].price);
    }
}