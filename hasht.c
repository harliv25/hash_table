#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SIZE 53
#define P 151
                            //defining array size and a prime number larger than total ASCII alphabet size which is 128 which will be used for hashing

typedef struct
{
    char* key;              //structure for storing pairs of key and values
    char* val;
} item;

typedef struct {            //structure which is the hash table itself
    int size;               //size of hash table or like the max slots in the table or array
    int count;              //the number of items currently stored inside the table
    item** items;           //pointer to array of pointers
} table;

static item* make_item(const char* k, const char* v)    //static means only this file can use it
{
    item* i = malloc(sizeof(item));                     //reserving memory on the heap for one item
    i->key = strdup(k);                                 //making our own copy of the key string
    i->val = strdup(v);                                 //making our own copy of the value string
    return i;                                           //returning the address of the new item
}

table* make_table(){
    table* t = malloc(sizeof(table));                   //reserving memory for the hash table struct
    t->size = SIZE;                                     //setting table size to 53
    t->count = 0;                                       //table starts empty so count is 0
    t->items = calloc(t->size, sizeof(item*));          //calloc creates the 53 slots and sets all of them to NULL empty
    return t;
}

static void del_item(item* i) {                         //freeing inside out so we dont lose the string addresses
    free(i->key);                                       //freeing the copied key string
    free(i->val);                                       //freenig the copied value string
    free(i);                                            //freeing the item struct itself
}

void del_table(table* t)
{
    for (int i = 0; i < t->size; i++) {                 //looping through all 53 slots
        if (t->items[i] != NULL)                        //if the slot isnt empty then delete the item inside it
        {
            del_item(t->items[i]);
        }
    }
    free(t->items);                                     //freeing the array of pointers
    free(t);                                            //then freeing the table struct itself
}

static int get_hash(const char* s, int a, int m){
    long h = 0;                                         //using long because the number gets large fast
    int len = strlen(s);                                //getting the length of the string key
    for (int i = 0; i < len; i++)
    {
        h += (long)pow(a, len - (i + 1)) * s[i];        //multiplying each letters ASCII value by a power of prime "a"
        h = h % m;                                      //keeping the hash number between 0 and m-1
    }
    return (int)h;                                      //returning the final slot index
}

void insert(table* t, const char* k, const char* v) {
    item* x = make_item(k, v);                          //create the new key and value item
    int idx = get_hash(k, P, t->size);                  //find which slot index this key belongs too

    while (t->items[idx] != NULL)                       //if the slot is already taken which means there is collision
    {
        if (strcmp(t->items[idx]->key, k) == 0){        //if the exact same key already exists it updates it
            del_item(t->items[idx]);                    //deleting the old item
            t->items[idx] = x;                          //putting the new item in its place
            return;
        }
        idx = (idx + 1) % t->size;                      //else moves to the next slot
    }
    t->items[idx] = x;                                  //if empty slot found so places the item here
    t->count++;                                         //increases the item count by 1
}

char* search(table* t, const char* k)
{
    int idx = get_hash(k, P, t->size);                  //calculating the index for the key
    while (t->items[idx] != NULL) {                     //keep checking until we hit an empty slot eventually
        if (strcmp(t->items[idx]->key, k) == 0)         //if keys match then we found it
        {
            return t->items[idx]->val;                  //return its value
        }
        idx = (idx + 1) % t->size;                      //moves to the next slot if there is a collision
    }
    return NULL;                                        //key wasnt found in the table
}

int main()
{
    table* t = make_table();                            //creating our empty hash table

    insert(t, "name", "Rohan");                         //inserting 3 key and value pairs
    insert(t, "city", "Mumbai");
    insert(t, "lang", "C");

    printf("%s\n", search(t, "name"));                  //looking up and printing each value
    printf("%s\n", search(t, "city"));
    printf("%s\n", search(t, "lang"));

    char* res = search(t, "age");                       //test searching for a key that doesnt exist
    if (res != NULL) {
        printf("%s\n", res);
    }
    else
    {
        printf("not found\n");
    }

    del_table(t);                                       //freeing up all allocated memory before exiting
    return 0;
}
