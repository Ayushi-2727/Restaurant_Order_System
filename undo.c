#include <stdio.h>
#include <stdlib.h>

// Same structure as order.c
struct OrderItem
{
    int item_code;
    char name[50];
    int quantity;
    float price;
    struct OrderItem *next;
};

// Stack node
struct Undo
{
    int item_code;
    int quantity;
    struct Undo *next;
};

// Top of stack
struct Undo *top = NULL;


// PUSH OPERATION

int pushUndo(int code, int qty)
{
    struct Undo *newNode;

    newNode = malloc(sizeof(struct Undo));

    if (newNode == NULL)
        return 0;

    newNode->item_code = code;
    newNode->quantity = qty;

    newNode->next = top;
    top = newNode;

    return 1;
}


// UNDO LAST ADD - POP OPERATION

void undoLastAdd(struct OrderItem **head)
{
    struct Undo *temp;
    struct OrderItem *current;
    struct OrderItem *prev = NULL;

    if (top == NULL)
    {
        printf("Nothing to undo!\n");
        return;
    }

    // Pop the top stack node
    temp = top;
    top = top->next;

    current = *head;

    // Find the item in the order list
    while (current != NULL)
    {
        if (current->item_code == temp->item_code)
            break;

        prev = current;
        current = current->next;
    }

    if (current == NULL)
    {
        printf("Item not found in order!\n");
        free(temp);
        return;
    }

    // Subtract the last added quantity
    current->quantity -= temp->quantity;

    // Remove node if quantity becomes zero
    if (current->quantity == 0)
    {
        if (prev == NULL)
            *head = current->next;
        else
            prev->next = current->next;

        free(current);
    }

    printf("Last addition undone successfully!\n");

    free(temp);
}


// CLEAR STACK

void clearUndoStack(void)
{
    struct Undo *temp;

    while (top != NULL)
    {
        temp = top;
        top = top->next;
        free(temp);
    }
}
