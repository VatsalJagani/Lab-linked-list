/*

Author : JAGANI VATSAL
            Computer Engineering
            DDIT,2014-18

 singly linked list with the features of
add at the beginning
            end
            after some data
            before some data
            at position
delete at particular position
            particular data
sort in ascending
        descending order   (nodes are moved, not only their data)
reverse the list

Build:  gcc -std=c99 -Wall -o linked_list linked_list.c
Run:    ./linked_list

*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct NODE
{
    int data;
    struct NODE *next;
} node;

typedef struct
{
    node *head;
    int length;
} list;

/* every list function returns one of these */
#define LL_OK 0
#define LL_NOT_FOUND (-1)     /* no such value or position */
#define LL_NO_MEMORY (-2)

static node *new_node(int data)
{
    node *n = malloc(sizeof *n);
    if (n != NULL) {
        n->data = data;
        n->next = NULL;
    }
    return n;
}

int insert_beginning(list *l, int data)
{
    node *n = new_node(data);
    if (n == NULL)
        return LL_NO_MEMORY;
    n->next = l->head;
    l->head = n;
    l->length++;
    return LL_OK;
}

int insert_end(list *l, int data)
{
    node **link = &l->head;
    node *n = new_node(data);
    if (n == NULL)
        return LL_NO_MEMORY;
    while (*link != NULL)
        link = &(*link)->next;
    *link = n;
    l->length++;
    return LL_OK;
}

/* position 1 is the first node; length + 1 adds at the end */
int insert_position(list *l, int position, int data)
{
    node **link = &l->head;
    node *n;
    int i;

    if (position < 1 || position > l->length + 1)
        return LL_NOT_FOUND;
    for (i = 1; i < position; i++)
        link = &(*link)->next;
    n = new_node(data);
    if (n == NULL)
        return LL_NO_MEMORY;
    n->next = *link;
    *link = n;
    l->length++;
    return LL_OK;
}

/* after the first node holding `after` */
int insert_after(list *l, int after, int data)
{
    node *temp = l->head, *n;

    while (temp != NULL && temp->data != after)
        temp = temp->next;
    if (temp == NULL)
        return LL_NOT_FOUND;
    n = new_node(data);
    if (n == NULL)
        return LL_NO_MEMORY;
    n->next = temp->next;
    temp->next = n;
    l->length++;
    return LL_OK;
}

/* before the first node holding `before` (that can be the head) */
int insert_before(list *l, int before, int data)
{
    node **link = &l->head;
    node *n;

    while (*link != NULL && (*link)->data != before)
        link = &(*link)->next;
    if (*link == NULL)
        return LL_NOT_FOUND;
    n = new_node(data);
    if (n == NULL)
        return LL_NO_MEMORY;
    n->next = *link;
    *link = n;
    l->length++;
    return LL_OK;
}

int delete_position(list *l, int position)
{
    node **link = &l->head;
    node *t;
    int i;

    if (position < 1 || position > l->length)
        return LL_NOT_FOUND;
    for (i = 1; i < position; i++)
        link = &(*link)->next;
    t = *link;
    *link = t->next;
    free(t);
    l->length--;
    return LL_OK;
}

/* removes the first node holding `data` */
int delete_data(list *l, int data)
{
    node **link = &l->head;
    node *t;

    while (*link != NULL && (*link)->data != data)
        link = &(*link)->next;
    if (*link == NULL)
        return LL_NOT_FOUND;
    t = *link;
    *link = t->next;
    free(t);
    l->length--;
    return LL_OK;
}

/*
   Insertion sort that moves whole nodes into a new list.
   Equal values keep their order. ascending = 0 sorts high to low.
*/
void sort(list *l, int ascending)
{
    node *sorted = NULL, *rest = l->head;

    while (rest != NULL) {
        node *n = rest;
        node **link = &sorted;
        rest = rest->next;
        while (*link != NULL &&
               (ascending ? (*link)->data <= n->data : (*link)->data >= n->data))
            link = &(*link)->next;
        n->next = *link;
        *link = n;
    }
    l->head = sorted;
}

void reverse(list *l)
{
    node *previous = NULL, *current = l->head;

    while (current != NULL) {
        node *next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }
    l->head = previous;
}

void free_list(list *l)
{
    while (l->head != NULL) {
        node *t = l->head;
        l->head = t->next;
        free(t);
    }
    l->length = 0;
}

void print(const list *l)
{
    const node *temp = l->head;
    printf("Length of List : %d\n", l->length);
    if (temp == NULL)
        printf("(empty)");
    while (temp != NULL) {
        printf("-> %d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}


/* ---------- menu ---------- */

/*
   Reads one whole number from its own line into *value.
   Returns 1 on success, 0 for a line that isn't a number, -1 at end of input.
*/
static int read_int(const char *prompt, int *value)
{
    char line[64], *end;
    long v;

    printf("%s", prompt);
    fflush(stdout);
    if (fgets(line, sizeof line, stdin) == NULL)
        return -1;
    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("That number is too long.\n");
        return 0;
    }
    v = strtol(line, &end, 10);
    while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
        end++;
    if (end == line || *end != '\0' || v < -2147483647L || v > 2147483647L) {
        printf("Please enter a whole number.\n");
        return 0;
    }
    *value = (int)v;
    return 1;
}

/* keeps asking until it gets a number; returns 0 at end of input */
static int ask_int(const char *prompt, int *value)
{
    int r;
    while ((r = read_int(prompt, value)) == 0)
        ;
    return r == 1;
}

static void report(int result)
{
    if (result == LL_NOT_FOUND)
        printf("Not found\n");
    else if (result == LL_NO_MEMORY)
        printf("Out of memory\n");
}

static void print_main_menu(void)
{
    printf("\n1. Add value\n");
    printf("2. Print list\n");
    printf("3. Delete value\n");
    printf("4. Sort ascending\n");
    printf("5. Sort descending\n");
    printf("6. Reverse list\n");
    printf("0. Exit\n");
}

/* returns 0 when input ends */
static int insert_menu(list *l)
{
    int choice, data, where;

    printf("1. Insert at beginning\n");
    printf("2. Insert at end\n");
    printf("3. Insert at position\n");
    printf("4. Insert after some element\n");
    printf("5. Insert before some element\n");
    if (!ask_int("Enter your choice : ", &choice))
        return 0;
    if (choice < 1 || choice > 5) {
        printf("INVALID CHOICE\n");
        return 1;
    }
    if (!ask_int("Enter data : ", &data))
        return 0;
    switch (choice) {
        case 1: report(insert_beginning(l, data)); break;
        case 2: report(insert_end(l, data)); break;
        case 3:
            printf("Positions 1 to %d\n", l->length + 1);
            if (!ask_int("Enter position : ", &where))
                return 0;
            report(insert_position(l, where, data));
            break;
        case 4:
            if (!ask_int("Insert after which data : ", &where))
                return 0;
            report(insert_after(l, where, data));
            break;
        case 5:
            if (!ask_int("Insert before which data : ", &where))
                return 0;
            report(insert_before(l, where, data));
            break;
    }
    print(l);
    return 1;
}

/* returns 0 when input ends */
static int delete_menu(list *l)
{
    int option, value;

    if (l->length < 1) {
        printf("Empty List\n");
        return 1;
    }
    printf("1. Position\n2. Data\n");
    if (!ask_int("Enter your choice : ", &option))
        return 0;
    if (option == 1) {
        if (!ask_int("Enter position to be deleted : ", &value))
            return 0;
        report(delete_position(l, value));
    } else if (option == 2) {
        if (!ask_int("Enter data to be deleted : ", &value))
            return 0;
        report(delete_data(l, value));
    } else {
        printf("INVALID CHOICE\n");
        return 1;
    }
    print(l);
    return 1;
}

#ifndef LINKED_LIST_NO_MAIN
int main(void)
{
    list l = {NULL, 0};
    int choice = 1, going = 1;

    while (going) {
        print_main_menu();
        if (!ask_int("Enter your choice : ", &choice))
            break;
        switch (choice) {
            case 1: going = insert_menu(&l); break;
            case 2: print(&l); break;
            case 3: going = delete_menu(&l); break;
            case 4: sort(&l, 1); print(&l); break;
            case 5: sort(&l, 0); print(&l); break;
            case 6: reverse(&l); print(&l); break;
            case 0: going = 0; break;
            default: printf("INVALID CHOICE\n"); break;
        }
    }
    free_list(&l);
    return 0;
}
#endif
