/* Unit tests for linked_list.c.  Run: make test */
#define LINKED_LIST_NO_MAIN
#include "../linked_list.c"

static int failures = 0;

/* keep the menu helpers referenced, since main() isn't built here */
int (*keep_insert_menu)(list *) = insert_menu;
int (*keep_delete_menu)(list *) = delete_menu;
void (*keep_print_main_menu)(void) = print_main_menu;

#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); failures++; } else { printf("PASS: %s\n", msg); } } while (0)

/* true if the list holds exactly want[0..n-1] and length agrees */
static int list_is(const list *l, const int *want, int n)
{
    const node *t = l->head;
    int i;
    if (l->length != n)
        return 0;
    for (i = 0; i < n; i++, t = t->next)
        if (t == NULL || t->data != want[i])
            return 0;
    return t == NULL;
}

static void fill(list *l, const int *values, int n)
{
    int i;
    free_list(l);
    for (i = 0; i < n; i++)
        insert_end(l, values[i]);
}

/* an array copy of the list, kept in step with random operations */
#define MAX_MODEL 64
static int model[MAX_MODEL];
static int model_n;

static void model_insert(int pos, int v)   /* pos 0-based */
{
    memmove(&model[pos + 1], &model[pos], (size_t)(model_n - pos) * sizeof model[0]);
    model[pos] = v;
    model_n++;
}

static void model_delete(int pos)
{
    memmove(&model[pos], &model[pos + 1], (size_t)(model_n - pos - 1) * sizeof model[0]);
    model_n--;
}

static int model_find(int v)
{
    int i;
    for (i = 0; i < model_n; i++)
        if (model[i] == v)
            return i;
    return -1;
}

static int cmp_up(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static int cmp_down(const void *a, const void *b) { return *(const int *)b - *(const int *)a; }

int main(void)
{
    list l = {NULL, 0};

    {
        int want[] = {3, 1, 2};
        insert_beginning(&l, 1);
        insert_end(&l, 2);
        insert_beginning(&l, 3);
        CHECK(list_is(&l, want, 3), "insert at beginning and end");
    }
    {
        int want[] = {9, 3, 7, 1, 2, 8};
        CHECK(insert_position(&l, 1, 9) == LL_OK, "insert at position 1");
        CHECK(insert_position(&l, 3, 7) == LL_OK, "insert in the middle");
        CHECK(insert_position(&l, 6, 8) == LL_OK, "insert at length + 1 is the end");
        CHECK(list_is(&l, want, 6), "positions land in the right places");
        CHECK(insert_position(&l, 0, 5) == LL_NOT_FOUND && insert_position(&l, 8, 5) == LL_NOT_FOUND,
              "positions 0 and length + 2 are refused");
        CHECK(l.length == 6, "a refused insert doesn't change the length");
    }
    {
        int want[] = {4, 9, 3, 7, 1, 2, 8, 5};
        CHECK(insert_before(&l, 9, 4) == LL_OK, "insert before the head");
        CHECK(insert_after(&l, 8, 5) == LL_OK, "insert after the last node");
        CHECK(list_is(&l, want, 8), "before head and after tail land right");
        CHECK(insert_before(&l, 42, 0) == LL_NOT_FOUND && insert_after(&l, 42, 0) == LL_NOT_FOUND,
              "missing value: nothing inserted");
        CHECK(l.length == 8, "missing value doesn't change the length");
    }
    {
        int want[] = {9, 3, 1, 2, 8};
        CHECK(delete_position(&l, 1) == LL_OK, "delete the head by position");
        CHECK(delete_position(&l, 7) == LL_OK, "delete the tail by position");
        CHECK(delete_data(&l, 7) == LL_OK, "delete by data");
        CHECK(list_is(&l, want, 5), "deletes leave the rest in order");
        CHECK(delete_data(&l, 42) == LL_NOT_FOUND, "deleting a missing value is refused");
        CHECK(delete_position(&l, 0) == LL_NOT_FOUND && delete_position(&l, 6) == LL_NOT_FOUND,
              "deleting a bad position is refused");
        CHECK(list_is(&l, want, 5), "refused deletes change nothing");
    }
    {
        int values[] = {5, -2, 5, 0, 9, 1, 5}, up[] = {-2, 0, 1, 5, 5, 5, 9}, down[] = {9, 5, 5, 5, 1, 0, -2};
        node *first_five;
        fill(&l, values, 7);
        first_five = l.head;
        sort(&l, 1);
        CHECK(list_is(&l, up, 7), "sort ascending with duplicates and negatives");
        CHECK(l.head->next->next->next == first_five, "sort moves nodes and keeps equal values in order");
        sort(&l, 0);
        CHECK(list_is(&l, down, 7), "sort descending");
        reverse(&l);
        CHECK(list_is(&l, up, 7), "reverse of descending is ascending");
    }
    {
        free_list(&l);
        sort(&l, 1);
        reverse(&l);
        CHECK(l.head == NULL && l.length == 0, "sort and reverse on an empty list are safe");
        CHECK(delete_position(&l, 1) == LL_NOT_FOUND && delete_data(&l, 1) == LL_NOT_FOUND,
              "deleting from an empty list is refused");
        CHECK(insert_after(&l, 1, 2) == LL_NOT_FOUND && insert_before(&l, 1, 2) == LL_NOT_FOUND,
              "insert after or before on an empty list is refused");
        CHECK(insert_position(&l, 1, 7) == LL_OK && l.length == 1, "insert at position 1 of an empty list");
        free_list(&l);
    }

    /* 20000 random operations, checked against an array after each one */
    {
        int step, ok = 1;
        srand(12345);
        model_n = 0;
        for (step = 0; step < 20000 && ok; step++) {
            int op = rand() % 9, v = rand() % 20 - 5, pos, r, i;
            if (model_n >= MAX_MODEL - 1 && op <= 4)
                op = 5;
            switch (op) {
                case 0: insert_beginning(&l, v); model_insert(0, v); break;
                case 1: insert_end(&l, v); model_insert(model_n, v); break;
                case 2:
                    pos = rand() % (model_n + 3);
                    r = insert_position(&l, pos, v);
                    if (pos >= 1 && pos <= model_n + 1) { ok = r == LL_OK; model_insert(pos - 1, v); }
                    else ok = r == LL_NOT_FOUND;
                    break;
                case 3: {
                    int after = rand() % 20 - 5;
                    i = model_find(after);
                    r = insert_after(&l, after, v);
                    if (i >= 0) { ok = r == LL_OK; model_insert(i + 1, v); } else ok = r == LL_NOT_FOUND;
                    break;
                }
                case 4: {
                    int before = rand() % 20 - 5;
                    i = model_find(before);
                    r = insert_before(&l, before, v);
                    if (i >= 0) { ok = r == LL_OK; model_insert(i, v); } else ok = r == LL_NOT_FOUND;
                    break;
                }
                case 5:
                    pos = rand() % (model_n + 2);
                    r = delete_position(&l, pos);
                    if (pos >= 1 && pos <= model_n) { ok = r == LL_OK; model_delete(pos - 1); }
                    else ok = r == LL_NOT_FOUND;
                    break;
                case 6:
                    i = model_find(v);
                    r = delete_data(&l, v);
                    if (i >= 0) { ok = r == LL_OK; model_delete(i); } else ok = r == LL_NOT_FOUND;
                    break;
                case 7:
                    if (rand() % 2) { sort(&l, 1); qsort(model, (size_t)model_n, sizeof model[0], cmp_up); }
                    else { sort(&l, 0); qsort(model, (size_t)model_n, sizeof model[0], cmp_down); }
                    break;
                case 8:
                    reverse(&l);
                    for (i = 0; i < model_n / 2; i++) {
                        int t = model[i]; model[i] = model[model_n - 1 - i]; model[model_n - 1 - i] = t;
                    }
                    break;
            }
            if (ok && !list_is(&l, model, model_n))
                ok = 0;
            if (!ok)
                printf("  mismatch at step %d, op %d\n", step, op);
        }
        CHECK(ok, "20000 random operations match an array");
        free_list(&l);
        CHECK(l.head == NULL && l.length == 0, "free_list empties the list");
    }

    printf(failures ? "\n%d FAILED\n" : "\nAll tests passed\n", failures);
    return failures ? 1 : 0;
}
