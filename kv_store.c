#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

// Structure for Key-Value Node
typedef struct Node {
    char *key;
    char *value;
    struct Node *next;
} Node;

// Structure for Hash Table
typedef struct HashTable {
    Node *buckets[TABLE_SIZE];
} HashTable;

// Hash Function (djb2 algorithm)
unsigned int hash(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % TABLE_SIZE;
}

// Create Hash Table
HashTable *create_table() {
    HashTable *table = malloc(sizeof(HashTable));
    for (int i = 0; i < TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
    return table;
}

// SET Key-Value
void set(HashTable *table, const char *key, const char *value) {
    unsigned int index = hash(key);
    Node *current = table->buckets[index];

    // Check if key already exists, update value
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            free(current->value);
            current->value = strdup(value);
            printf("[OK] Updated key '%s'\n", key);
            return;
        }
        current = current->next;
    }

    // Key doesn't exist, create new node
    Node *new_node = malloc(sizeof(Node));
    new_node->key = strdup(key);
    new_node->value = strdup(value);
    new_node->next = table->buckets[index];
    table->buckets[index] = new_node;
    printf("[OK] Inserted ('%s' -> '%s')\n", key, value);
}

// GET Value by Key
void get(HashTable *table, const char *key) {
    unsigned int index = hash(key);
    Node *current = table->buckets[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            printf("[VALUE] %s\n", current->value);
            return;
        }
        current = current->next;
    }
    printf("[NOT FOUND] Key '%s' does not exist.\n", key);
}

// DELETE Key-Value
void delete_key(HashTable *table, const char *key) {
    unsigned int index = hash(key);
    Node *current = table->buckets[index];
    Node *prev = NULL;

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            if (prev == NULL) {
                table->buckets[index] = current->next;
            } else {
                prev->next = current->next;
            }
            free(current->key);
            free(current->value);
            free(current);
            printf("[OK] Deleted key '%s'\n", key);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("[NOT FOUND] Cannot delete. Key '%s' does not exist.\n", key);
}

// Free Table Memory
void free_table(HashTable *table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node *current = table->buckets[i];
        while (current != NULL) {
            Node *temp = current;
            current = current->next;
            free(temp->key);
            free(temp->value);
            free(temp);
        }
    }
    free(table);
}

int main() {
    HashTable *db = create_table();
    char command[10], key[50], value[100];

    printf("===========================================\n");
    printf("   C In-Memory Key-Value Store (Redis-like)\n");
    printf("   Commands: SET <key> <val> | GET <key>   \n");
    printf("             DEL <key>       | EXIT        \n");
    printf("===========================================\n\n");

    while (1) {
        printf("kv_db> ");
        if (scanf("%s", command) == EOF) break;

        if (strcmp(command, "SET") == 0 || strcmp(command, "set") == 0) {
            scanf("%s %s", key, value);
            set(db, key, value);
        } else if (strcmp(command, "GET") == 0 || strcmp(command, "get") == 0) {
            scanf("%s", key);
            get(db, key);
        } else if (strcmp(command, "DEL") == 0 || strcmp(command, "del") == 0) {
            scanf("%s", key);
            delete_key(db, key);
        } else if (strcmp(command, "EXIT") == 0 || strcmp(command, "exit") == 0) {
            printf("Exiting database. Goodbye!\n");
            break;
        } else {
            printf("[ERROR] Unknown command. Use SET, GET, DEL, or EXIT.\n");
        }
    }

    free_table(db);
    return 0;
}
