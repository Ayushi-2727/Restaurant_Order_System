#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

extern MYSQL *conn;

// Sales structure
struct Sale
{
    int order_id;
    int table_no;
    float total;
    char date[30];
};


// DISPLAY SALES REPORT

void salesReport(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    struct Sale *sales;
    int count = 0;
    int i;
    float totalSales = 0;

    if (mysql_query(conn,
        "SELECT ORDER_ID, TABLE_NO, TOTAL, ORDER_DATE "
        "FROM ORDERS "
        "WHERE STATUS = 'SERVED' "
        "ORDER BY ORDER_DATE") != 0)
    {
        printf("Sales report failed: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve sales!\n");
        return;
    }

    // Count records
    count = mysql_num_rows(result);

    if (count == 0)
    {
        printf("\nNo served orders found!\n");
        mysql_free_result(result);
        return;
    }

    // Allocate memory for sales
    sales = malloc(count * sizeof(struct Sale));

    if (sales == NULL)
    {
        printf("Memory allocation failed!\n");
        mysql_free_result(result);
        return;
    }

    i = 0;

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        sales[i].order_id = atoi(row[0]);
        sales[i].table_no = atoi(row[1]);
        sales[i].total = atof(row[2]);

        snprintf(sales[i].date, sizeof(sales[i].date),
                 "%s", row[3]);

        totalSales += sales[i].total;

        i++;
    }

    mysql_free_result(result);

    // Display report
    printf("\n========== SALES REPORT ==========\n");

    printf("ORDER ID\tTABLE NO\tTOTAL\tDATE\n");

    for (i = 0; i < count; i++)
    {
        printf("%d\t\t%d\t\t%.2f\t%s\n",
               sales[i].order_id,
               sales[i].table_no,
               sales[i].total,
               sales[i].date);
    }

    printf("\nTotal Orders: %d\n", count);
    printf("Total Sales: %.2f\n", totalSales);

    free(sales);
}