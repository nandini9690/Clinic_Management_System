#include "patient.h"

typedef struct HashNode {
    Patient* data;
    struct HashNode* next;
} HashNode;

static HashNode* hash_table[TABLE_SIZE] = {NULL};

static int hash_fn(int id) {
    return id % TABLE_SIZE;
}

void hash_insert(Patient* p) {
    int idx = hash_fn(p->id);
    HashNode* node = (HashNode*)malloc(sizeof(HashNode));
    node->data = p;
    node->next = hash_table[idx];
    hash_table[idx] = node;
}

Patient* hash_search(int id) {
    int idx = hash_fn(id);
    HashNode* curr = hash_table[idx];
    while (curr) {
        if (curr->data->id == id) return curr->data;
        curr = curr->next;
    }
    return NULL;
}