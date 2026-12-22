
# 🍽️ Restaurant Order System

## C Programming | MySQL | Data Structures

**1. Project Overview**

The Restaurant Order System is a menu-driven application developed using C Programming and MySQL Database.

The main purpose of this project is to manage restaurant activities such as displaying food items, searching menu items, taking customer orders, calculating bills, managing kitchen orders, and generating daily sales reports.

This project combines C programming, Data Structures, and Database Management to create a simple and organized restaurant management application.

The system allows restaurant staff to perform different operations through a menu-driven interface. It also stores important information permanently in a MySQL database.

**2. Objectives of the Project**

1. To display available food items with their item codes, names, prices, and categories.
2. To search for a food item using its item code.
3. To sort food items according to their prices.
4. To take customer orders by entering item codes and quantities.
5. To calculate the total bill automatically.
6. To remove items from the current order.
7. To undo the last item addition.
8. To save customer orders in the MySQL database.
9. To manage pending kitchen orders using a queue.
10. To update order status after serving.
11. To generate today's sales report.
12. To allow administrators to add new menu items and update existing item prices.

**3. Technologies Used**

Technology| Purpose
C Programming| Main application development
MySQL| Permanent storage of restaurant data
MySQL C API| Connecting C with MySQL
Structures| Organizing menu, order and sales information
Arrays| Storing menu items
Binary Search| Searching menu items
Singly Linked List| Managing customer orders
Stack| Undo operation
Linked Queue| Managing kitchen orders
Merge Sort| Sorting menu items and sales
VS Code| Writing and compiling C programs
MySQL Workbench| Creating and managing database tables
Git and GitHub| Version control and collaboration

**4. Project Folder Structure**

Restaurant_Order_System/
│
├── main.c
├── menu.c
├── order.c
├── kitchen.c
├── sorting.c
├── undo.c
├── restaurant.sql
└── README.md

Description of Each File

**1. main.c – Main Program**

- Establishes the connection with the MySQL database.
- Displays the main menu.
- Accepts the user's choice.
- Calls the required functions from different C files.
- Handles the main program execution.
- Closes the database connection when the user exits.

**2. menu.c – Menu Management**

Manages restaurant menu-related operations, such as displaying, searching, adding and updating food items.
It uses Binary Search to search menu items using their item codes.

**3. order.c – Order Management**

Handles customer orders using a Singly Linked List.
It manages adding and removing items, calculating bills, displaying orders and saving order details in MySQL.

**4. kitchen.c – Kitchen Management**

Manages pending customer orders using a Linked Queue.
The queue follows FIFO (First In, First Out), meaning the first order placed is served first.

**5. undo.c – Undo Functionality**

Implements the undo operation using a Stack.
The stack follows LIFO (Last In, First Out), meaning the most recently added item is undone first.

**6. sorting.c – Sorting and Sales Report**

Uses Merge Sort to sort menu items according to their prices and organize sales information.
It also handles the daily sales report.

**5. Data Structures Used**

Data Structure / Algorithm| Application
Array| Storing menu items
Singly Linked List| Managing customer orders
Stack| Undo functionality
Linked Queue| Kitchen order management
Binary Search| Searching menu items
Merge Sort| Sorting menu and sales records

**6. MySQL Database Design**

**Database Name: "RESTAURANT"**

The project uses three main tables:

**MENU**

Stores available food items.

Column| Description
ITEM_CODE| Unique food item code
NAME| Food item name
PRICE| Price of the item
CATEGORY| Food category

**ORDERS**

Stores customer order information.

Column| Description
ORDER_ID| Unique order identification number
TABLE_NO| Customer table number
TOTAL| Total bill amount
STATUS| Order status
ORDER_DATE| Date and time of order

**ORDER_ITEMS**

Stores individual food items belonging to each order.

Column| Description
ORDER_ID| Reference to the customer order
ITEM_CODE| Reference to the menu item
QUANTITY| Number of items ordered
PRICE| Price of the item

Foreign keys maintain relationships between the tables.

**7. C and MySQL Connectivity**

The application connects to MySQL using the MySQL C API.
Header file:
#include <mysql.h>
Connection pointer:
MYSQL *conn;
Database initialization:
conn = mysql_init(NULL);
Database connection:
mysql_real_connect(
    conn,
    "127.0.0.1",
    "your_username",
    "your_password",
    "RESTAURANT",
    3306,
    NULL,
    0
);
The "mysql_query()" function executes SQL queries from the C program.
The following functions help retrieve database records:

- "mysql_store_result()"
- "mysql_fetch_row()"
- "mysql_num_rows()"
- "mysql_free_result()"

The connection is closed using:
mysql_close(conn);
Replace the username and password with your local MySQL credentials.

**8. Overall Working**

1. The user starts the Restaurant Order System.
2. The program connects to the MySQL database.
3. Menu items are loaded from the database.
4. The main menu is displayed.
5. The user selects an operation.
6. The program performs the selected operation.
7. Customer orders are saved in MySQL.
8. New orders are added to the kitchen queue.
9. The kitchen manages pending orders.
10. The order status is updated after serving.
11. The sales report displays sales information.

**9. Main Features**

- Menu Display
- Food Item Search
- Menu Sorting by Price
- Customer Order Management
- Add and Remove Food Items
- Automatic Bill Calculation
- Undo Last Item Addition
- MySQL Order Storage
- Kitchen Order Management
- FIFO Order Serving
- Order Status Management
- Daily Sales Report
- Add New Menu Items
- Update Menu Prices

**10. How to Run the Project**

Requirements

- GCC Compiler
- MySQL Server
- MySQL Workbench
- MySQL C API / MySQL Connector
- Visual Studio Code

**Database Setup**

1. Open MySQL Workbench.
2. Connect to the MySQL server.
3. Open the "restaurant.sql" file.
4. Execute the SQL script.
5. Verify that the RESTAURANT database and its tables have been created.

Compile the C Files

Compile all C files together because their functions are connected.
gcc main.c menu.c order.c kitchen.c sorting.c undo.c -o restaurant.exe -I"path_to_mysql_include" -L"path_to_mysql_lib" -lmysql
Run the Application
./restaurant.exe
Make sure the MySQL server is running and the database credentials in "main.c" match your local configuration.

**11. Learning Outcomes**

Through this project, we learned:

1. How to develop a menu-driven application using C.
2. How to connect C programming with MySQL.
3. How to create and manage relational database tables.
4. How to implement arrays and linked lists.
5. How to implement Stack and Queue.
6. How Binary Search works.
7. How Merge Sort works.
8. How to perform database operations using SQL queries.
9. How to divide a project into multiple C files.
10. How to collaborate using GitHub.

**12. Conclusion**

The Restaurant Order System demonstrates the practical implementation of C Programming, Data Structures, and MySQL Database connectivity.
It provides an organized way to manage restaurant menus, customer orders, kitchen operations, and sales reports.
By developing this project, we gained practical knowledge of implementing data structures in real-world applications and connecting a C application with a relational database.

**13. Project Contributors**

The project was developed collaboratively by the following six team members.

Team Member| Contribution| GitHub Profile

Ayushi Bhalerao| Database Design and Main Program Integration ("restaurant.sql", "main.c")| "Ayushi-2727" (https://github.com/Ayushi-2727)

Mansi Bhoir| Menu Management ("menu.c")| "mansinb32-coder" (https://github.com/mansinb32-coder)

Sanskriti Gupta| Sorting and Sales Report ("sorting.c")| "qauntamkriti" (https://github.com/qauntamkriti)

Divya Thakur| Order Management ("order.c")| "divyathakur8765-jpg" (https://github.com/divyathakur8765-jpg)

Chinmai Pachupate| Undo Functionality ("undo.c")| "chinmaipachupate13-oss" (https://github.com/chinmaipachupate13-oss)

Naincy Chaurasiya| Kitchen Management ("kitchen.c")| "NaincyChaurasiya" (https://github.com/NaincyChaurasiya)

---

Project: Restaurant Order System
Language: C Programming
Database: MySQL
Project Type: Academic Group Project
Version Control: Git and GitHub
