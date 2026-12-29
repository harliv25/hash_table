#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SIZE 53
#define P 151

typedef struct
{
    char* key;
    char* val;
} item;

typedef struct {
    int size;
    int count;
    item** items;
} table;

static item* make_item(const char* k, const char* v)
{
    item* i = malloc(sizeof(item));
    i->key = strdup(k);
    i->val = strdup(v);
    return i;
}

table* make_table(){
    table* t = malloc(sizeof(table));
    t->size = SIZE;
    t->count = 0;
    t->items = calloc(t->size, sizeof(item*));
    return t;
}

static void del_item(item* i) {
    free(i->key);
    free(i->val);
    free(i);
}

void del_table(table* t)
{
    for (int i = 0; i < t->size; i++) {
        if (t->items[i] != NULL)
        {
            del_item(t->items[i]);
        }
    }
    free(t->items);
    free(t);
}

static int get_hash(const char* s, int a, int m){
    long h = 0;
    int len = strlen(s);
    for (int i = 0; i < len; i++)
    {
        h += (long)pow(a, len - (i + 1)) * s[i];
        h = h % m;
    }
    return (int)h;
}

void insert(table* t, const char* k, const char* v) {
    item* x = make_item(k, v);
    int idx = get_hash(k, P, t->size);

    while (t->items[idx] != NULL)
    {
        if (strcmp(t->items[idx]->key, k) == 0){
            del_item(t->items[idx]);
            t->items[idx] = x;
            return;
        }
        idx = (idx + 1) % t->size;
    }
    t->items[idx] = x;
    t->count++;
}

char* search(table* t, const char* k)
{
    int idx = get_hash(k, P, t->size);
    while (t->items[idx] != NULL) {
        if (strcmp(t->items[idx]->key, k) == 0)
        {
            return t->items[idx]->val;
        }
        idx = (idx + 1) % t->size;
    }
    return NULL;
}

int main()
{
    table* t = make_table();

    insert(t, "name", "Rohan");
    insert(t, "city", "Mumbai");
    insert(t, "lang", "C");

    printf("%s\n", search(t, "name"));
    printf("%s\n", search(t, "city"));
    printf("%s\n", search(t, "lang"));

    char* res = search(t, "age");
    if (res != NULL) {
        printf("%s\n", res);
    }
    else
    {
        printf("not found\n");
    }

    del_table(t);
    return 0;
}