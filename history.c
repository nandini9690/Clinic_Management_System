#include "patient.h"

typedef struct StackNode {
    Patient* data;
    struct StackNode* next;
} StackNode;

static StackNode* top = NULL;

void push_history(Patient* p) {
    StackNode* node = (StackNode*)malloc(sizeof(StackNode));
    node->data = p;
    node->next = top;
    top = node;
}

void get_history_json(char* buffer) {
    strcpy(buffer, "[");
    StackNode* curr = top;
    char item[512];
    while (curr) {
        snprintf(item, sizeof(item),
                 "{\"id\":%d,\"name\":\"%s\",\"age\":%d,\"diagnosis\":\"%s\"}%s",
                 curr->data->id, curr->data->name, curr->data->age, curr->data->diagnosis,
                 curr->next ? "," : "");
        strcat(buffer, item);
        curr = curr->next;
    }
    strcat(buffer, "]");
}