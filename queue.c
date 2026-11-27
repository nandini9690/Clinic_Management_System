#include "patient.h"

typedef struct QNode {
    Patient* data;
    struct QNode* next;
} QNode;

static QNode *front = NULL, *rear = NULL;

void enqueue_normal(Patient* p) {
    QNode* node = (QNode*)malloc(sizeof(QNode));
    node->data = p;
    node->next = NULL;
    if (!rear) {
        front = rear = node;
        return;
    }
    rear->next = node;
    rear = node;
}

Patient* dequeue_normal() {
    if (!front) return NULL;
    QNode* temp = front;
    Patient* p = temp->data;
    front = front->next;
    if (!front) rear = NULL;
    free(temp);
    return p;
}

void get_normal_queue_json(char* buffer) {
    strcpy(buffer, "[");
    QNode* curr = front;
    char item[256];
    while (curr) {
        snprintf(item, sizeof(item), "{\"id\":%d,\"name\":\"%s\",\"severity\":%d}%s",
                 curr->data->id, curr->data->name, curr->data->severity,
                 curr->next ? "," : "");
        strcat(buffer, item);
        curr = curr->next;
    }
    strcat(buffer, "]");
}