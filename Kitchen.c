#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

extern MYSQL *conn;

// Kitchen queue node
struct Node
{
    int order_id;
    struct Node *next;
};

// Front and rear pointers
struct Node *front = NULL;
struct Node *rear = NULL;


// CHECK EMPTY

int isEmpty(void)
{
    return front == NULL;
}


// ENQUEUE - ADD ORDER

int addOrder(int id)
{
    struct Node *newNode;

    newNode = malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return 0;
    }

    newNode->order_id = id;
    newNode->next = NULL;

    if (front == NULL)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    return 1;
}


// LOAD PENDING ORDERS FROM DATABASE

void loadKitchenOrders(void)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (mysql_query(conn,
        "SELECT ORDER_ID FROM ORDERS "
        "WHERE STATUS = 'PLACED' "
        "ORDER BY ORDER_ID ASC") != 0)
    {
        printf("Kitchen loading failed: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
        return;

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        addOrder(atoi(row[0]));
    }

    mysql_free_result(result);
}


// DISPLAY KITCHEN QUEUE

void displayOrders(void)
{
    struct Node *temp = front;

    if (isEmpty())
    {
        printf("\nNo pending orders!\n");
        return;
    }

    printf("\n===== KITCHEN QUEUE =====\n");

    while (temp != NULL)
    {
        printf("Order ID: %d\n", temp->order_id);
        temp = temp->next;
    }
}


// SERVE NEXT ORDER

void serveNext(MYSQL *conn)
{
    struct Node *temp;
    char query[200];
    int id;

    if (isEmpty())
    {
        printf("No orders to serve!\n");
        return;
    }

    id = front->order_id;

    snprintf(query, sizeof(query),
             "UPDATE ORDERS SET STATUS = 'SERVED' "
             "WHERE ORDER_ID = %d AND STATUS = 'PLACED'",
             id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Unable to serve order: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_affected_rows(conn) != 1)
    {
        printf("Order was not updated in database!\n");
        return;
    }

    // Dequeue only after successful database update
    temp = front;
    front = front->next;

    if (front == NULL)
        rear = NULL;

    printf("\nOrder %d served successfully!\n", id);

    free(temp);
}


// FREE QUEUE

void freeQueue(void)
{
    struct Node *temp;

    while (front != NULL)
    {
        temp = front;
        front = front->next;
        free(temp);
    }

    rear = NULL;
}
