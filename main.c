#include "hasht.h"

int main() {
    
    HashTable* table = create_table(5);
    
    insert(table, "acd", 100);
    insert(table, "www", 200);
    insert(table, "orange", 300);
    insert(table, "qweqw", 400);
    insert(table, "wqes", 500);
    
    print_table(table);
    
    int value;
    
    if (get(table, "www", &value)) {
        printf("%d\n", value);
    }
    
    if (get(table, "orange", &value)) {
        printf("%d\n", value);
    }
    
    if (get(table, "pin", &value)) {
        printf("Found: %d\n", value);
    } else {
        printf("not found\n");
    }
    
    insert(table, "acd", 150);
    
    if (get(table, "acd", &value)) {
        printf("%d\n", value);
    }
    
    if (delete(table, "orange")) {
        printf("Ora deleted\n");
    }
    
    print_table(table);
    
    HashTable* table2 = create_table(2);
    
    insert_auto(&table2, "a", 1);
    insert_auto(&table2, "b", 2);
    print_table(table2);
    
    insert_auto(&table2, "c", 3);
    print_table(table2);
    
    free_table(table);
    free_table(table2);
    
    return 0;
}