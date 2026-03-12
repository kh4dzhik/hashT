#include "hasht.h"
#include <stdio.h> 
#include <stdlib.h>  
#include <string.h> 


HashTable* create_table(int size) 
{
    HashTable* table = (HashTable*)malloc(sizeof(HashTable));
    if (!table) return NULL;
    
    table->size = size;
    table->count = 0;
    
    // allocate memory for array of pointers to buckets
    table->buckets = (Element**)calloc(size, sizeof(Element*));
    if (!table->buckets) {
        free(table);
        return NULL;
    }
    
    return table;
}


unsigned int hash(const char* key, int table_size) 
{
    unsigned int hash_value = 0;
    
    for (int i = 0; key[i] != '\0'; i++) {
        hash_value = hash_value * 31 + key[i];
    }
    return hash_value % table_size;
}


Element* create_element(const char* key, int value) 
{
    Element* element = (Element*)malloc(sizeof(Element));
    if (!element) return NULL;
    
    // allocate m for key and copy argkey to elementkey 
    element->key = (char*)malloc(strlen(key) + 1);
    if (!element->key) {
        free(element);
        return NULL;
    }
    strcpy(element->key, key);
    
    element->value = value;
    element->next = NULL;
    
    return element;
}


int delete(HashTable* table, const char* key) 
{
    if (!table || !key) return 0;
    
    unsigned int index = hash(key, table->size);

    Element* current = table->buckets[index];
    Element* prev = NULL;
    
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            if (prev == NULL) {
                // delete first
                table->buckets[index] = current->next;
            } 
            else {
                // not first
                prev->next = current->next;
            }
            
            free(current->key);
            free(current);
            table->count--;
            return 1;
        }
        
        prev = current;
        current = current->next;
    }
    
    return 0;  // not found
}


void insert(HashTable* table, const char* key, int value) 
{
    if (!table || !key) return;
    
    unsigned int index = hash(key, table->size);
    
    // check if the key already exists, if so then update the value of the element (listnode)
    Element* current = table->buckets[index];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            current->value = value;
            return;
        }
        current = current->next;
    }

    Element* new_element = create_element(key, value);
    if (!new_element) return;
    
    // add to the beginning
    new_element->next = table->buckets[index];
    table->buckets[index] = new_element;
    table->count++;
}


int get(HashTable* table, const char* key, int* result) 
{
    if (!table || !key || !result) return 0;
    
    unsigned int index = hash(key, table->size);
    
    Element* current = table->buckets[index];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            *result = current->value;
            return 1;
        }
        current = current->next;
    }
    
    return 0;
}


void free_table(HashTable* table) 
{
    if (!table) return;
    
    for (int i = 0; i < table->size; i++) {
        Element* current = table->buckets[i];
        while (current != NULL) {
            Element* temp = current;
            current = current->next;
            free(temp->key);
            free(temp);
        }
    }
    
    free(table->buckets);
    free(table);
}


void print_table(HashTable* table) 
{
    if (!table) return;
    
    printf("hashtable (size %d, elements %d):\n", table->size, table->count);
    
    for (int i = 0; i < table->size; i++) {
        if (table->buckets[i] != NULL) {
            printf("buckets[%d]: ", i);
            Element* current = table->buckets[i];
            while (current != NULL) {
                printf("(%s: %d) -> ", current->key, current->value);
                current = current->next;
            }
            printf("NULL\n");
        }
    }
}



void rehash(HashTable** table, int new_size) {
    if (!table || !*table) return;
    
    HashTable* old_table = *table;
    HashTable* new_table = create_table(new_size);
    
    for (int i = 0; i < old_table->size; i++) {
        Element* current = old_table->buckets[i];
        while (current != NULL) {
            insert(new_table, current->key, current->value);
            current = current->next;
        }
    }
    
    free_table(old_table);
    
    *table = new_table;
}


void insert_auto(HashTable** table, const char* key, int value) {
    if (!table || !*table) return;
    
    // if its 70% full we will rewrite it by doubling the size
    if ((*table)->count >= (*table)->size * 0.7) {
        rehash(table, (*table)->size * 2);
    }
    
    insert(*table, key, value);
}