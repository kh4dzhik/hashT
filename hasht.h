#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Element {
    char* key;        
    int value;           // int for a while
    struct Element* next;  // next node (element) in the linked list
} Element;

typedef struct {
    Element** buckets;     // array of points to buckets
    int size;            // table size
    int count;           // number of buckets in table
} HashTable;



HashTable* create_table(int size);
void free_table(HashTable* table);
unsigned int hash(const char* key, int table_size);
void insert(HashTable* table, const char* key, int value);
int get(HashTable* table, const char* key, int* result);
int delete(HashTable* table, const char* key);
void print_table(HashTable* table);
void insert_auto(HashTable** table, const char* key, int value);
void rehash(HashTable** table, int new_size);

#endif